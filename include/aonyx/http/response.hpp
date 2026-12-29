/**
 * @brief HTTP response types.
 *
 * Defines the response structure used throughout the HTTP stack.
 */

#pragma once

#include <string>
#include <string_view>

#include <aonyx/http/headers.hpp>

namespace aonyx
{
namespace http
{
/**
 * @brief Representation of an outgoing HTTP response.
 *
 * The status defaults to 200 so that a handler which only sets the
 * body still produces a well-formed response.
 */
struct response
{
    int status = 200;

    std::string body;

    http::headers headers;

    response& text(std::string_view body_text, int status_code = 200)
    {
        status = status_code;
        body = body_text;
        headers.set("Content-Type", "text/plain; charset=utf-8");
        return *this;
    }
    response& html(std::string_view body_html, int status_code = 200)
    {
        status = status_code;
        body = body_html;
        headers.set("Content-Type", "text/html; charset=utf-8");
        return *this;
    }
    response& json(std::string_view body_json, int status_code = 200)
    {
        status = status_code;
        body = body_json;
        headers.set("Content-Type", "application/json");
        return *this;
    }
};
} // namespace http
} // namespace aonyx
