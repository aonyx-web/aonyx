/**
 * @brief HTTP server module.
 *
 * Provides the server class for handling incoming HTTP requests
 * on a configurable address and port with a pluggable router.
 */

#pragma once

#include <aonyx/http/server/middleware.hpp>
#include <aonyx/http/server/router.hpp>
#include <chrono>
#include <cstddef>
#include <memory>
#include <string>

namespace aonyx
{
namespace http
{
/** @brief Runtime options for the HTTP server. */
struct server_options
{
    /** @brief Address to bind. Use "::" for IPv6, "127.0.0.1" for loopback only. */
    std::string address = "0.0.0.0";
    /** @brief TCP port to bind. 0 selects an ephemeral port. */
    unsigned short port = 8080;
    /** @brief Worker thread count. 0 uses hardware concurrency. */
    std::size_t threads = 0;
    /** @brief Maximum request header size in bytes. */
    std::size_t max_header_size = 8192;
    /** @brief Maximum request body size in bytes. */
    std::size_t max_body_size = 1024 * 1024;
    /** @brief Deadline for reading a request and writing its response. */
    std::chrono::milliseconds request_timeout{30000};
};

/**
 * @brief Core HTTP server using the pimpl idiom.
 *
 * Listens on the specified address and port and dispatches incoming
 * requests through the registered router.
 */
class server
{
public:
    /** @brief Construct a server listening on 0.0.0.0:8080. */
    server();
    /** @brief Construct a server listening on the given @p port. */
    explicit server(unsigned short port);
    /** @brief Construct a server with explicit options. */
    explicit server(server_options options);
    /** @brief Destroy the server and release its resources. */
    ~server();

    server(const server&) = delete;
    server& operator=(const server&) = delete;

    /** @brief Start the server's main event loop (blocking). */
    void run();
    /** @brief Stop accepting and return from run(). Safe to call from another thread. */
    void stop();
    /** @brief The actual bound port (useful when options.port is 0). */
    unsigned short port() const;
    /** @brief Access the router to register routes. */
    http::router& router();

    /** @brief Register a global middleware. */
    void use(middleware_t mw);
    /** @brief Register a prefix-scoped middleware. */
    void use(const std::string_view prefix, middleware_t mw);

    void serve_static(const std::string_view prefix, const std::string& root_dir, serve_static_options opts = {});

private:
    class server_impl;
    std::unique_ptr<server_impl> pimpl_;
};
} // namespace http
} // namespace aonyx
