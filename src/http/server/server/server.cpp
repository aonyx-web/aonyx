/** @brief Implementation of the HTTP server public interface (pimpl wrapper). */

#include "http/server/server/server_impl.hpp"
#include <aonyx/http/server/server.hpp>

namespace aonyx::http
{

/** @brief Construct a server listening on the default port 8080. */
server::server() : pimpl_(std::make_unique<server_impl>(server_options{}))
{
}

/** @brief Construct a server listening on the given port.
 *  @param port The TCP port to bind to. */
server::server(unsigned short port) : pimpl_(std::make_unique<server_impl>(server_options{.port = port}))
{
}

server::server(server_options options) : pimpl_(std::make_unique<server_impl>(std::move(options)))
{
}

/** @brief Destroy the server, releasing the pimpl. */
server::~server()
{
}

/** @brief Start the server (blocking call, runs the io_context). */
void server::run()
{
    pimpl_->run();
}

void server::stop()
{
    pimpl_->stop();
}

unsigned short server::port() const
{
    return pimpl_->port();
}

/** @brief Access the router to register routes.
 *  @return Reference to the server's router. */
router& server::router()
{
    return pimpl_->router();
}

void server::use(middleware_t mw)
{
    pimpl_->router().use(std::move(mw));
}

void server::use(const std::string_view prefix, middleware_t mw)
{
    pimpl_->router().use(prefix, std::move(mw));
}

void server::serve_static(const std::string_view prefix, const std::string& root_dir, serve_static_options opts)
{
    pimpl_->router().serve_static(prefix, root_dir, std::move(opts));
}

} // namespace aonyx::http
