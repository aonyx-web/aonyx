/** @brief HTTP session: owns a socket, reads requests, dispatches, and sends responses. */

#pragma once

#include <aonyx/http/server/router.hpp>
#include <aonyx/http/server/server.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/beast/core/flat_buffer.hpp>
#include <boost/beast/core/tcp_stream.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/http/parser.hpp>
#include <boost/beast/http/string_body.hpp>
#include <memory>
#include <optional>

class session : public std::enable_shared_from_this<session>
{
public:
    session(boost::asio::ip::tcp::socket socket, const aonyx::http::router& router, aonyx::http::server_options options)
        : stream_(std::move(socket)), router_(router), options_(std::move(options))
    {
    }

    void run();

private:
    void read();
    void handle_request();
    void send_error(int status, const char* body);

    boost::beast::tcp_stream stream_;
    boost::beast::flat_buffer buffer_;
    std::optional<boost::beast::http::request_parser<boost::beast::http::string_body>> parser_;
    const aonyx::http::router& router_;
    aonyx::http::server_options options_;
};
