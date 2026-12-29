cmake_minimum_required(VERSION 3.21)

project(aonyx_find_package_test LANGUAGES CXX)

set(
    AONYX_TEST_COMPONENTS
    ""
    CACHE STRING
    "Components to request and link; empty requests the package without COMPONENTS"
)

if(AONYX_TEST_COMPONENTS)
    find_package(aonyx 0.1 REQUIRED COMPONENTS ${AONYX_TEST_COMPONENTS})
    set(consumers ${AONYX_TEST_COMPONENTS})
else()
    find_package(aonyx 0.1 REQUIRED)
    set(consumers util css dom http aonyx)
endif()

set(util_source util.cpp)
set(css_source ../../examples/css_literals.cpp)
set(dom_source dom.cpp)
set(http_source http.cpp)
set(aonyx_source ../../examples/minimum.cpp)

foreach(component IN LISTS consumers)
    add_executable(consumer_${component} ${${component}_source})
    target_link_libraries(consumer_${component} PRIVATE aonyx::${component})
endforeach()
