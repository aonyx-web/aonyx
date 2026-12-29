/** @brief Implementation of the HTTP client (fetch, get, post, put, delete). */

#include <aonyx/http/client/client.hpp>

#include <tuple>

#include <aonyx/http/method.hpp>
#include <aonyx/http/response.hpp>

#include <openssl/ssl.h>
#include <openssl/x509.h>
#include <openssl/x509_vfy.h>

#include <boost/asio/connect.hpp>
#include <boost/asio/ip/address.hpp>
#include <boost/asio/ip/tcp.hpp>
// Deliberately not <boost/asio/ssl.hpp>: the umbrella header pulls in
// rfc2818_verification, which does not compile with Boost 1.83 against
// OpenSSL 4 (ASN1_STRING is opaque there). Hostname verification below
// uses OpenSSL's own X509_VERIFY_PARAM hostname check instead.
#include <boost/asio/ssl/context.hpp>
#include <boost/asio/ssl/stream.hpp>
#include <boost/asio/ssl/stream_base.hpp>
#include <boost/asio/ssl/verify_mode.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/core/tcp_stream.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/ssl.hpp>
#include <boost/beast/version.hpp>
#include <boost/url.hpp>
#include <stdexcept>

namespace beast = boost::beast;
namespace net = boost::asio;
namespace ssl = boost::asio::ssl;
using tcp = net::ip::tcp;

namespace aonyx
{
namespace http
{
namespace client
{
namespace helper
{
/** @brief Convert an aonyx HTTP method to a Boost.Beast verb.
 *  @param method The aonyx method enum value.
 *  @return The corresponding Boost.Beast HTTP verb. */
beast::http::verb convert(aonyx::http::method method)
{
    switch (method)
    {
        case aonyx::http::method::get:
            return beast::http::verb::get;
        case aonyx::http::method::head:
            return beast::http::verb::head;
        case aonyx::http::method::post:
            return beast::http::verb::post;
        case aonyx::http::method::put:
            return beast::http::verb::put;
        case aonyx::http::method::patch:
            return beast::http::verb::patch;
        case aonyx::http::method::delete_:
            return beast::http::verb::delete_;
        case aonyx::http::method::options:
            return beast::http::verb::options;
        default:
            return beast::http::verb::unknown;
    }
}

/** @brief Parse a URL into host, port, target path, and SSL flag.
 *  @param url The URL string to parse.
 *  @return A tuple of (host, port, target, is_https).
 *  @throws std::invalid_argument if the URL is malformed. */
std::tuple<std::string, std::string, std::string, bool> parse_url(const std::string_view url)
{
    auto result = boost::urls::parse_uri(url);
    if (result.has_error())
    {
        throw std::invalid_argument("invalid URL: " + std::string(url));
    }

    auto u = result.value();

    std::string host = std::string(u.host());
    std::string target = std::string(u.encoded_target());
    if (target.empty())
    {
        target = "/";
    }

    bool is_https = (u.scheme() == "https");
    std::string port;
    if (u.has_port())
    {
        port = std::string(u.port());
    }
    else
    {
        port = is_https ? "443" : "80";
    }

    return {host, port, target, is_https};
}

/** @brief Perform an HTTP request over an already-connected stream.
 *  @tparam Stream The stream type (e.g. tcp::socket or ssl::stream).
 *  @param stream The connected stream to write/read on.
 *  @param host The Host header value.
 *  @param target The request target path.
 *  @param method The HTTP method.
 *  @param body The request body.
 *  @param headers Additional HTTP headers.
 *  @return The parsed HTTP response. */
template <typename Stream>
aonyx::http::response do_fetch(
    Stream& stream,
    const std::string_view host,
    const std::string_view target,
    const aonyx::http::method method,
    const std::string_view body,
    const http::headers& headers
)
{
    beast::http::request<beast::http::string_body> req;
    req.method(convert(method));
    req.target(target);
    req.version(11);
    req.set(beast::http::field::host, host);
    for (const auto& [key, value] : headers)
    {
        req.set(key, value);
    }
    req.body() = body;
    req.prepare_payload();
    req.keep_alive(true);

    beast::http::write(stream, req);

    beast::flat_buffer buf;
    beast::http::response_parser<beast::http::dynamic_body> parser;
    if (method == aonyx::http::method::head)
        parser.skip(true); // HEAD responses carry no body
    beast::http::read(stream, buf, parser);
    auto res = parser.release();

    aonyx::http::response response;
    response.status = res.result_int();
    response.body = beast::buffers_to_string(res.body().data());

    for (const auto& field : res.base())
    {
        response.headers.emplace(std::string(field.name_string()), std::string(field.value()));
    }

    return response;
}
} // namespace helper

/** @brief Perform an HTTP GET request.
 *  @param url The target URL.
 *  @param body The request body (typically empty for GET).
 *  @param headers Additional HTTP headers.
 *  @return The HTTP response. */
aonyx::http::response
get(const std::string_view url, const std::string_view body, const http::headers headers, timeout_t timeout)
{
    return fetch(url, aonyx::http::method::get, body, headers, timeout);
}
/** @brief Perform an HTTP POST request.
 *  @param url The target URL.
 *  @param body The request body.
 *  @param headers Additional HTTP headers.
 *  @return The HTTP response. */
aonyx::http::response
post(const std::string_view url, const std::string_view body, const http::headers headers, timeout_t timeout)
{
    return fetch(url, aonyx::http::method::post, body, headers, timeout);
}
/** @brief Perform an HTTP PUT request.
 *  @param url The target URL.
 *  @param body The request body.
 *  @param headers Additional HTTP headers.
 *  @return The HTTP response. */
aonyx::http::response
put(const std::string_view url, const std::string_view body, const http::headers headers, timeout_t timeout)
{
    return fetch(url, aonyx::http::method::put, body, headers, timeout);
}
/** @brief Perform an HTTP DELETE request.
 *  @param url The target URL.
 *  @param body The request body.
 *  @param headers Additional HTTP headers.
 *  @return The HTTP response. */
aonyx::http::response
delete_(const std::string_view url, const std::string_view body, const http::headers headers, timeout_t timeout)
{
    return fetch(url, aonyx::http::method::delete_, body, headers, timeout);
}

/** @brief Perform an HTTP request to a URL with the given method.
 *  @param url The target URL.
 *  @param method The HTTP method.
 *  @param body The request body.
 *  @param headers Additional HTTP headers.
 *  @return The HTTP response. */
aonyx::http::response fetch(
    const std::string_view url,
    const aonyx::http::method method,
    const std::string_view body,
    const http::headers headers,
    timeout_t timeout
)
{
    const auto [host, port, target, is_https] = helper::parse_url(url);
    return fetch(host, port, target, method, body, headers, is_https, timeout);
}

aonyx::http::response head(const std::string_view url, const http::headers headers, timeout_t timeout)
{
    return fetch(url, aonyx::http::method::head, "", headers, timeout);
}

aonyx::http::response
patch(const std::string_view url, const std::string_view body, const http::headers headers, timeout_t timeout)
{
    return fetch(url, aonyx::http::method::patch, body, headers, timeout);
}

aonyx::http::response options(const std::string_view url, const http::headers headers, timeout_t timeout)
{
    return fetch(url, aonyx::http::method::options, "", headers, timeout);
}
/** @brief Perform an HTTP request to an already-parsed host/port/target.
 *  @param host The hostname.
 *  @param port The port string.
 *  @param target The request path.
 *  @param method The HTTP method.
 *  @param body The request body.
 *  @param headers Additional HTTP headers.
 *  @param is_https Whether to use TLS.
 *  @return The HTTP response. */
aonyx::http::response fetch(
    const std::string_view host,
    const std::string_view port,
    const std::string_view target,
    const aonyx::http::method method,
    const std::string_view body,
    const http::headers headers,
    bool is_https,
    timeout_t timeout
)
{
    net::io_context ioc;
    tcp::resolver resolver(ioc);
    const auto endpoints = resolver.resolve(host, port);

    if (is_https)
    {
        ssl::context ssl_context(ssl::context::tls_client);
        ssl_context.set_default_verify_paths();
        ssl_context.set_verify_mode(ssl::verify_peer);

        beast::ssl_stream<beast::tcp_stream> stream(ioc, ssl_context);

        std::string host_str(host);
        boost::system::error_code addr_ec;
        boost::asio::ip::make_address(host_str, addr_ec);
        bool is_ip = !addr_ec;
        if (!is_ip && !SSL_set_tlsext_host_name(stream.native_handle(), host_str.c_str()))
        {
            boost::system::error_code ec{static_cast<int>(::ERR_get_error()), boost::asio::error::get_ssl_category()};
            throw boost::system::system_error{ec};
        }
        // Verify that the certificate was issued for this host, not
        // merely that it chains to a trusted CA.
        if (is_ip)
        {
            X509_VERIFY_PARAM_set1_ip_asc(SSL_get0_param(stream.native_handle()), host_str.c_str());
        }
        else
        {
            auto* param = SSL_get0_param(stream.native_handle());
            X509_VERIFY_PARAM_set_hostflags(param, X509_CHECK_FLAG_NO_PARTIAL_WILDCARDS);
            if (!X509_VERIFY_PARAM_set1_host(param, host_str.c_str(), 0))
            {
                boost::system::error_code ec{
                    static_cast<int>(::ERR_get_error()), boost::asio::error::get_ssl_category()
                };
                throw boost::system::system_error{ec};
            }
        }

        stream.next_layer().expires_after(timeout);
        stream.next_layer().connect(endpoints);
        stream.next_layer().expires_after(timeout);
        stream.handshake(ssl::stream_base::client);
        stream.next_layer().expires_after(timeout);

        auto response = helper::do_fetch(stream, host, target, method, body, headers);

        boost::system::error_code ec;
        stream.shutdown(ec);
        stream.next_layer().close();

        return response;
    }
    else
    {
        beast::tcp_stream stream(ioc);
        stream.expires_after(timeout);
        stream.connect(endpoints);
        stream.expires_after(timeout);

        auto response = helper::do_fetch(stream, host, target, method, body, headers);

        boost::system::error_code ec;
        stream.socket().shutdown(tcp::socket::shutdown_both, ec);
        stream.close();

        return response;
    }
}
} // namespace client
} // namespace http
} // namespace aonyx
