#include <aonyx.hpp>

using namespace aonyx::dom;

int main()
{
    aonyx::http::server server;

    server.router().get("/", [](AONYX_PARAM(req, res)) { res.html(p("hello, aonyx!!").to_string()); });

    server.run();

    return 0;
}
