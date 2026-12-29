/** @brief Implementation of the server_impl (accept loop and worker threads). */

#include "http/server/server/server_impl.hpp"
#include "http/server/session/session.hpp"
#include <boost/asio/ip/address.hpp>
#include <boost/beast/http.hpp>
#include <thread>
#include <vector>

namespace aonyx::http
{
server::server_impl::server_impl(server_options options)
    : options_(std::move(options)), io_(),
      acceptor_(io_, {boost::asio::ip::make_address(options_.address), options_.port}), accept_timer_(io_)
{
    acceptor_.set_option(boost::asio::socket_base::reuse_address(true));
}

void server::server_impl::run()
{
    accept();

    auto num_threads = options_.threads;
    if (num_threads == 0)
        num_threads = std::thread::hardware_concurrency();
    if (num_threads == 0)
        num_threads = 4;

    std::vector<std::thread> threads;
    threads.reserve(num_threads - 1);
    for (std::size_t i = 0; i + 1 < num_threads; ++i)
    {
        threads.emplace_back([this] { io_.run(); });
    }
    io_.run();
    for (auto& t : threads)
    {
        if (t.joinable())
            t.join();
    }
}

void server::server_impl::stop()
{
    if (stopped_.exchange(true))
        return;
    boost::asio::post(
        io_,
        [this]
        {
            boost::system::error_code ec;
            acceptor_.close(ec);
            accept_timer_.cancel();
            io_.stop();
        }
    );
    // When run() has not started yet there is no thread to execute the
    // posted handler, so stop the context directly as well.
    io_.stop();
}

unsigned short server::server_impl::port() const
{
    return acceptor_.local_endpoint().port();
}

void server::server_impl::accept()
{
    acceptor_.async_accept(
        [this](boost::beast::error_code ec, boost::asio::ip::tcp::socket socket)
        {
            if (stopped_)
                return;
            if (!ec)
            {
                std::make_shared<session>(std::move(socket), router_, options_)->run();
                this->accept();
                return;
            }
            if (ec == boost::asio::error::operation_aborted)
                return;
            // Back off instead of spinning on a persistent accept error
            // (for example running out of file descriptors).
            accept_timer_.expires_after(std::chrono::milliseconds(100));
            accept_timer_.async_wait(
                [this](boost::beast::error_code wait_ec)
                {
                    if (!wait_ec && !stopped_)
                        this->accept();
                }
            );
        }
    );
}

router& server::server_impl::router()
{
    return router_;
}
} // namespace aonyx::http
