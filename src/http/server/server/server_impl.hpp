/** @brief Internal pimpl class for the HTTP server. */

#pragma once

#include <aonyx/http/server/router.hpp>
#include <aonyx/http/server/server.hpp>
#include <atomic>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/steady_timer.hpp>

namespace aonyx::http
{
class server::server_impl
{
public:
    explicit server_impl(server_options options);
    void run();
    void stop();
    unsigned short port() const;
    aonyx::http::router& router();

private:
    void accept();

    server_options options_;
    boost::asio::io_context io_;
    boost::asio::ip::tcp::acceptor acceptor_;
    boost::asio::steady_timer accept_timer_;
    aonyx::http::router router_;
    std::atomic<bool> stopped_{false};
};
} // namespace aonyx::http
