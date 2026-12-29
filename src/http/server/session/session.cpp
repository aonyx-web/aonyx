/** @brief Implementation of the HTTP session (read request, dispatch, send response). */

#include "http/server/session/session.hpp"
#include "http/server/helper/convert.hpp"

void session::run()
{
    read();
}

void session::read()
{
    parser_.emplace();
    parser_->header_limit(options_.max_header_size);
    parser_->body_limit(options_.max_body_size);
    stream_.expires_after(options_.request_timeout);

    auto self = shared_from_this();
    boost::beast::http::async_read(
        stream_,
        buffer_,
        *parser_,
        [self](boost::beast::error_code ec, std::size_t)
        {
            if (ec == boost::beast::http::error::body_limit)
            {
                self->send_error(413, "413 Payload Too Large");
                return;
            }
            if (ec == boost::beast::http::error::header_limit)
            {
                self->send_error(431, "431 Request Header Fields Too Large");
                return;
            }
            if (ec)
                return;
            self->handle_request();
        }
    );
}

void session::send_error(int status, const char* body)
{
    auto res = std::make_shared<boost::beast::http::response<boost::beast::http::string_body>>();
    res->result(static_cast<boost::beast::http::status>(status));
    res->body() = body;
    res->set(boost::beast::http::field::content_type, "text/plain; charset=utf-8");
    res->keep_alive(false);
    res->prepare_payload();

    stream_.expires_after(options_.request_timeout);
    auto self = shared_from_this();
    boost::beast::http::async_write(
        stream_,
        *res,
        [self, res](boost::beast::error_code, std::size_t)
        {
            boost::system::error_code ec;
            self->stream_.socket().shutdown(boost::asio::ip::tcp::socket::shutdown_send, ec);
        }
    );
}

void session::handle_request()
{
    auto req = parser_->release();
    bool keep_alive = req.keep_alive();

    std::shared_ptr<boost::beast::http::response<boost::beast::http::string_body>> res;
    try
    {
        const auto converted = aonyx::impl::http::helper::request::convert(req);
        if (converted.path.find('\0') != std::string::npos)
        {
            send_error(400, "400 Bad Request");
            return;
        }
        aonyx::http::response response;
        router_.dispatch(converted, response);
        res = std::make_shared<boost::beast::http::response<boost::beast::http::string_body>>(
            aonyx::impl::http::helper::response::convert(response)
        );
        if (converted.method == aonyx::http::method::head)
        {
            // prepare_payload() recomputed Content-Length from the
            // (discarded) body; restore the GET-equivalent length.
            if (auto length = response.headers.get("Content-Length"))
                res->set(boost::beast::http::field::content_length, std::string(*length));
        }
    }
    catch (...)
    {
        // The router already converts handler exceptions to 500; this
        // guards the conversion layer itself.
        aonyx::http::response response;
        response.text("500 Internal Server Error", 500);
        res = std::make_shared<boost::beast::http::response<boost::beast::http::string_body>>(
            aonyx::impl::http::helper::response::convert(response)
        );
    }
    res->keep_alive(keep_alive);

    stream_.expires_after(options_.request_timeout);
    auto self = shared_from_this();
    boost::beast::http::async_write(
        stream_,
        *res,
        [self, res](boost::beast::error_code ec, std::size_t)
        {
            if (ec)
                return;
            if (res->keep_alive())
            {
                self->read();
            }
            else
            {
                boost::system::error_code ec_shutdown;
                self->stream_.socket().shutdown(boost::asio::ip::tcp::socket::shutdown_send, ec_shutdown);
            }
        }
    );
}
