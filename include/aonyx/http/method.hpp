/**
 * @brief HTTP method definitions.
 *
 * Enumerates the standard HTTP methods supported by the library.
 */

#pragma once

namespace aonyx
{
namespace http
{
/**
 * @brief Supported HTTP request methods.
 *
 * Includes GET, HEAD, POST, PUT, PATCH, DELETE, OPTIONS, and a
 * sentinel for unrecognised methods.
 */
enum class method
{
    get,
    head,
    post,
    put,
    patch,
    delete_,
    options,
    unknown
};
} // namespace http
} // namespace aonyx
