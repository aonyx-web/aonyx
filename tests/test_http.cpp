#include <aonyx/http/client/client.hpp>
#include <aonyx/http/headers.hpp>
#include <aonyx/http/response.hpp>
#include <aonyx/http/server/router.hpp>
#include <aonyx/http/server/server.hpp>
#include <boost/test/unit_test.hpp>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <thread>

namespace http = aonyx::http;

namespace
{
http::request make_request(http::method method, std::string path)
{
    http::request req;
    req.method = method;
    req.path = std::move(path);
    return req;
}
} // namespace

BOOST_AUTO_TEST_SUITE(HttpTests)

BOOST_AUTO_TEST_CASE(headers_are_case_insensitive_and_keep_duplicates)
{
    http::headers h;
    h.emplace("Set-Cookie", "a=1");
    h.emplace("set-cookie", "b=2");
    h["Authorization"] = "secret";

    BOOST_TEST(h.contains("authorization"));
    BOOST_TEST(h.get("AUTHORIZATION").value() == "secret");
    BOOST_TEST(h.get_all("SET-COOKIE").size() == 2u);
    BOOST_TEST(h.size() == 3u);

    h.set("set-cookie", "c=3");
    BOOST_TEST(h.get_all("Set-Cookie").size() == 1u);
    BOOST_TEST(h.get("set-cookie").value() == "c=3");
}

BOOST_AUTO_TEST_CASE(response_defaults_and_helpers)
{
    http::response res;
    BOOST_TEST(res.status == 200);

    res.json("{}");
    BOOST_TEST(res.headers.get("content-type").value() == "application/json");
    res.html("<p>x</p>", 201);
    BOOST_TEST(res.status == 201);
    BOOST_TEST(res.headers.get("Content-Type").value().starts_with("text/html"));
}

BOOST_AUTO_TEST_CASE(router_backtracks_to_wildcard)
{
    http::router router;
    router.get("/users/new/profile", [](AONYX_PARAM(req, res)) { res.text("new"); });
    router.get<int>("/users/{id}/settings",
                    [](AONYX_PARAM(req, res), int id) { res.text("settings:" + std::to_string(id)); });

    http::response res;
    router.dispatch(make_request(http::method::get, "/users/new/settings"), res);
    BOOST_TEST(res.status == 400); // "new" is not an int, but the route matched

    http::response res2;
    router.dispatch(make_request(http::method::get, "/users/42/settings"), res2);
    BOOST_TEST(res2.status == 200);
    BOOST_TEST(res2.body == "settings:42");

    http::response res3;
    router.dispatch(make_request(http::method::get, "/users/new/profile"), res3);
    BOOST_TEST(res3.body == "new");
}

BOOST_AUTO_TEST_CASE(middleware_exception_becomes_500)
{
    http::router router;
    router.use([](AONYX_PARAM(req, res), http::next_t) { throw std::runtime_error("boom"); });
    router.get("/", [](AONYX_PARAM(req, res)) { res.text("ok"); });

    http::response res;
    router.dispatch(make_request(http::method::get, "/"), res);
    BOOST_TEST(res.status == 500);
}

BOOST_AUTO_TEST_CASE(double_next_calls_handler_once)
{
    http::router router;
    int calls = 0;
    router.use([](AONYX_PARAM(req, res), http::next_t next) {
        next();
        next();
    });
    router.get("/", [&](AONYX_PARAM(req, res)) {
        ++calls;
        res.text("ok");
    });

    http::response res;
    router.dispatch(make_request(http::method::get, "/"), res);
    BOOST_TEST(calls == 1);
}

BOOST_AUTO_TEST_CASE(method_not_allowed_and_automatic_options)
{
    http::router router;
    router.get("/thing", [](AONYX_PARAM(req, res)) { res.text("ok"); });

    http::response res;
    router.dispatch(make_request(http::method::post, "/thing"), res);
    BOOST_TEST(res.status == 405);
    BOOST_TEST(res.headers.get("Allow").value().find("GET") != std::string_view::npos);

    http::response res2;
    router.dispatch(make_request(http::method::options, "/thing"), res2);
    BOOST_TEST(res2.status == 204);
    BOOST_TEST(res2.headers.contains("allow"));

    http::response res3;
    router.dispatch(make_request(http::method::post, "/missing"), res3);
    BOOST_TEST(res3.status == 404);
}

BOOST_AUTO_TEST_CASE(head_falls_back_to_get_without_body)
{
    http::router router;
    router.get("/thing", [](AONYX_PARAM(req, res)) { res.text("hello"); });

    http::response res;
    router.dispatch(make_request(http::method::head, "/thing"), res);
    BOOST_TEST(res.status == 200);
    BOOST_TEST(res.body.empty());
    BOOST_TEST(res.headers.get("Content-Length").value() == "5");
}

BOOST_AUTO_TEST_CASE(patch_routing)
{
    http::router router;
    router.patch("/thing", [](AONYX_PARAM(req, res)) { res.text("patched"); });

    http::response res;
    router.dispatch(make_request(http::method::patch, "/thing"), res);
    BOOST_TEST(res.body == "patched");
}

BOOST_AUTO_TEST_CASE(serve_static_rejects_escape_and_dotdirs)
{
    namespace fs = std::filesystem;
    auto base = fs::temp_directory_path() / "aonyx_static_test";
    fs::remove_all(base);
    fs::create_directories(base / "public" / ".git");
    std::ofstream(base / "public" / "index.html") << "hello";
    std::ofstream(base / "public" / ".git" / "config") << "secret";
    std::ofstream(base / "secret.txt") << "outside";
    fs::create_directory_symlink(base, base / "public" / "escape");

    http::router router;
    router.serve_static("/static", (base / "public").string());

    http::response ok;
    router.dispatch(make_request(http::method::get, "/static/index.html"), ok);
    BOOST_TEST(ok.status == 200);
    BOOST_TEST(ok.body == "hello");

    for (const char* path : {"/static/../secret.txt", "/static/.git/config", "/static/escape/secret.txt"})
    {
        http::response res;
        router.dispatch(make_request(http::method::get, path), res);
        BOOST_TEST(res.status == 404);
    }

    http::response post;
    router.dispatch(make_request(http::method::post, "/static/index.html"), post);
    BOOST_TEST(post.status == 404);

    fs::remove_all(base);
}

BOOST_AUTO_TEST_CASE(server_round_trip_and_stop)
{
    http::server server(http::server_options{.address = "127.0.0.1", .port = 0, .threads = 2});
    server.router().get("/hello", [](AONYX_PARAM(req, res)) { res.text("world"); });
    auto port = server.port();
    BOOST_TEST(port != 0);

    std::thread runner([&] { server.run(); });
    auto res = http::client::get("http://127.0.0.1:" + std::to_string(port) + "/hello");
    BOOST_TEST(res.status == 200);
    BOOST_TEST(res.body == "world");

    auto head = http::client::head("http://127.0.0.1:" + std::to_string(port) + "/hello");
    BOOST_TEST(head.status == 200);
    BOOST_TEST(head.body.empty());
    BOOST_TEST(head.headers.get("content-length").value() == "5");

    server.stop();
    runner.join();
}

BOOST_AUTO_TEST_SUITE_END()
