#include <aonyx/http/client/client.hpp>
#include <aonyx/http/server/server.hpp>

int main()
{
    aonyx::http::server server;
    server.router().get("/", [](const aonyx::http::request&, aonyx::http::response& res) { res.text("hello"); });
    server.run();
}
