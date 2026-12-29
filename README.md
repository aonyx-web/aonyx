<p align="center"><img width="500" alt="aonyx" src="https://github.com/user-attachments/assets/e21c3aca-1986-4940-abc4-d462d443eabb" /></p>

<div align="center">
<a href="https://github.com/aonyx-web/aonyx/blob/main/LICENCE"><img src="https://img.shields.io/badge/license-MIT-4aaa4a"></a>
</div>

<p align="center">English | <a href="./docs/README-jp.md">日本語</a></p>

**aonyx** is a brand new web framework for C++ !!

## requires
- C++23 (CI: GCC 15 / 16, Clang 22)
- CMake 3.23 or later
- Boost (Asio, Beast, URL)
- OpenSSL
- nlohmann/json

> **Status:** aonyx is experimental (0.1.x). The API may change
> between minor versions. The server speaks HTTP/1.1 only; put a
> reverse proxy in front of it for TLS termination.

## Features
- **Routing**: GET/HEAD/POST/PUT/PATCH/DELETE/OPTIONS, typed path
  parameters (`/users/{id}`), middleware, static file serving.
- **JSON**: JSON support.
- **HTML DOM**: HTML DOM support with escaping.
- **Concurrency**: Multi-threaded server with request timeouts and
  header/body size limits.
- **Client**: HTTP/HTTPS client requests with certificate and
  hostname verification.
- **CSS**: C++ objects for CSS properties and stylesheets, with unit
  literals (`10_px`, `1.5_rem`, `100_per`, `0.2_s`) and `calc()`
  arithmetic (`100_per - 2_rem`).

The library is split into `aonyx::http`, `aonyx::dom`, `aonyx::css`,
and `aonyx::util` CMake targets; link only what you need, or use
`aonyx::aonyx` for everything.

## How to build and install

```bash
git clone https://github.com/aonyx-web/aonyx.git
cd aonyx
mkdir build
cd build
cmake ..
cmake --build .
sudo cmake --install .
```

To install only some of the components, pass `--component`. CMake does
not install required components for you, so install them as well:

```bash
sudo cmake --install . --component aonyx_package
sudo cmake --install . --component aonyx_util
sudo cmake --install . --component aonyx_css
```

| Install component | CMake target | Requires |
| --- | --- | --- |
| `aonyx_package` | (none; the CMake package files) | |
| `aonyx_util` | `aonyx::util` | `aonyx_package` |
| `aonyx_css` | `aonyx::css` | `aonyx_package`, `aonyx_util` |
| `aonyx_dom` | `aonyx::dom` | `aonyx_package`, `aonyx_util`, `aonyx_css` |
| `aonyx_http` | `aonyx::http` | `aonyx_package`, Boost, OpenSSL |
| `aonyx_aonyx` | `aonyx::aonyx` | all of the above, nlohmann/json |

## How to integrate into your CMake project

### Using `find_package` (after install)

```cmake
find_package(aonyx REQUIRED)

target_link_libraries(your_target PRIVATE aonyx::aonyx)
```

With `COMPONENTS`, only the dependencies of the requested components are
searched for. For example, this does not need Boost or OpenSSL:

```cmake
find_package(aonyx REQUIRED COMPONENTS css)

target_link_libraries(your_target PRIVATE aonyx::css)
```

Without `COMPONENTS`, every installed component is loaded.

### Using `add_subdirectory` (FetchContent / submodule)

```cmake
include(FetchContent)
FetchContent_Declare(
    aonyx
    GIT_REPOSITORY https://github.com/aonyx-web/aonyx.git
    GIT_TAG main
)
set(AONYX_BUILD_EXAMPLES OFF)
set(AONYX_INSTALL OFF)
FetchContent_MakeAvailable(aonyx)

target_link_libraries(your_target PRIVATE aonyx::aonyx)
```

## Special Thanks
I deeply appreciate the help of the following people.

<table>
  <tr>
    <td width="80" align="center">
      <a href="https://github.com/yaito3014">
        <img
          src="https://avatars.githubusercontent.com/u/29890657?v=4"
          width="50"
          alt="yaito3014"
        ><br>
        <sub>yaito3014</sub>
      </a>
    </td>
  </tr>
</table>
