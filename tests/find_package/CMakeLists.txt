cmake_minimum_required(VERSION 3.21)

project(aonyx_find_package_test LANGUAGES CXX)

find_package(aonyx 0.1 REQUIRED)

# Reuses an example so the link pulls in the HTTP server's private dependencies.
add_executable(consumer ${CMAKE_CURRENT_SOURCE_DIR}/../../examples/minimum.cpp)
target_link_libraries(consumer PRIVATE aonyx::aonyx)
