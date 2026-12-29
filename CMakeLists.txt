cmake_minimum_required(VERSION 3.23)

project(aonyx VERSION 0.1.3 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(
    AONYX_BUILD_EXAMPLES
    "Build the example executables"
    ${PROJECT_IS_TOP_LEVEL}
)
option(
    AONYX_INSTALL
    "Generate install and package-config rules"
    ${PROJECT_IS_TOP_LEVEL}
)
option(AONYX_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})

find_package(Boost CONFIG REQUIRED COMPONENTS url)
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json REQUIRED)

# The library is split into components so that users who only need,
# for example, the HTTP server do not have to compile the CSS
# property headers. aonyx::aonyx links every component and keeps the
# original all-in-one behaviour.
#
#   aonyx::util  header-only utilities
#   aonyx::css   CSS property / stylesheet types
#   aonyx::dom   HTML DOM types (depends on css for style attributes)
#   aonyx::http  HTTP client and server
#   aonyx::aonyx everything, plus JSON support

function(aonyx_glob out_var)
    file(GLOB_RECURSE ${out_var} CONFIGURE_DEPENDS ${ARGN})
    set(${out_var} ${${out_var}} PARENT_SCOPE)
endfunction()

aonyx_glob(AONYX_UTIL_HEADERS ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/util/*.hpp)
aonyx_glob(AONYX_CSS_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/css.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/css/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/css/*.ipp)
aonyx_glob(AONYX_DOM_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/dom.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/dom/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/dom/*.ipp)
aonyx_glob(AONYX_HTTP_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/http/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/http/*.ipp)
aonyx_glob(AONYX_AGGREGATE_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/version.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/aonyx/wrap/*.hpp)
aonyx_glob(AONYX_HTTP_PRIVATE_HEADERS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp)
aonyx_glob(AONYX_CSS_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/css/*.cpp)
aonyx_glob(AONYX_DOM_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/dom/*.cpp)
aonyx_glob(AONYX_HTTP_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/http/*.cpp)

add_library(aonyx_util INTERFACE)
set_target_properties(aonyx_util PROPERTIES EXPORT_NAME util)
target_sources(
    aonyx_util
    INTERFACE
        FILE_SET aonyx_util_headers
            TYPE HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
            FILES ${AONYX_UTIL_HEADERS}
)
target_compile_features(aonyx_util INTERFACE cxx_std_23)
add_library(aonyx::util ALIAS aonyx_util)

add_library(aonyx_css)
set_target_properties(aonyx_css PROPERTIES DEBUG_POSTFIX d OUTPUT_NAME aonyx-css EXPORT_NAME css)
target_sources(
    aonyx_css
    PUBLIC
        FILE_SET aonyx_css_headers
            TYPE HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
            FILES ${AONYX_CSS_HEADERS}
    PRIVATE ${AONYX_CSS_SOURCES}
)
target_link_libraries(aonyx_css PUBLIC aonyx::util)
target_compile_features(aonyx_css PUBLIC cxx_std_23)
add_library(aonyx::css ALIAS aonyx_css)

add_library(aonyx_dom)
set_target_properties(aonyx_dom PROPERTIES DEBUG_POSTFIX d OUTPUT_NAME aonyx-dom EXPORT_NAME dom)
target_sources(
    aonyx_dom
    PUBLIC
        FILE_SET aonyx_dom_headers
            TYPE HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
            FILES ${AONYX_DOM_HEADERS}
    PRIVATE ${AONYX_DOM_SOURCES}
)
target_link_libraries(aonyx_dom PUBLIC aonyx::css aonyx::util)
target_compile_features(aonyx_dom PUBLIC cxx_std_23)
add_library(aonyx::dom ALIAS aonyx_dom)

add_library(aonyx_http)
set_target_properties(aonyx_http PROPERTIES DEBUG_POSTFIX d OUTPUT_NAME aonyx-http EXPORT_NAME http)
target_sources(
    aonyx_http
    PUBLIC
        FILE_SET aonyx_http_headers
            TYPE HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
            FILES ${AONYX_HTTP_HEADERS}
    PRIVATE
        FILE_SET aonyx_http_private_headers
            TYPE HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src
            FILES ${AONYX_HTTP_PRIVATE_HEADERS}
    PRIVATE ${AONYX_HTTP_SOURCES}
)
target_include_directories(aonyx_http PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(
    aonyx_http
    PUBLIC aonyx::util
    PRIVATE Boost::headers Boost::url OpenSSL::SSL OpenSSL::Crypto
)
target_compile_features(aonyx_http PUBLIC cxx_std_23)
add_library(aonyx::http ALIAS aonyx_http)

add_library(aonyx INTERFACE)
set_target_properties(aonyx PROPERTIES EXPORT_NAME aonyx)
target_sources(
    aonyx
    INTERFACE
        FILE_SET aonyx_aggregate_headers
            TYPE HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
            FILES ${AONYX_AGGREGATE_HEADERS}
)
target_link_libraries(
    aonyx
    INTERFACE aonyx::css aonyx::dom aonyx::http nlohmann_json::nlohmann_json
)
target_compile_features(aonyx INTERFACE cxx_std_23)
add_library(aonyx::aonyx ALIAS aonyx)

if(AONYX_BUILD_EXAMPLES)
    add_executable(example examples/main.cpp)
    target_link_libraries(example PRIVATE aonyx::aonyx)

    add_executable(example_minimum examples/minimum.cpp)
    target_link_libraries(example_minimum PRIVATE aonyx::aonyx)

    add_executable(example_top examples/top.cpp)
    target_link_libraries(example_top PRIVATE aonyx::aonyx)

    add_executable(example_css_literals examples/css_literals.cpp)
    target_link_libraries(example_css_literals PRIVATE aonyx::css)
endif()

if(AONYX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(AONYX_INSTALL)
    configure_package_config_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/cmake/aonyx-config.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/aonyx-config.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aonyx
    )

    write_basic_package_version_file(
        ${CMAKE_CURRENT_BINARY_DIR}/aonyx-config-version.cmake
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMinorVersion
    )

    # Every component requires util, so util also carries the package files.
    install(
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/aonyx-config.cmake
            ${CMAKE_CURRENT_BINARY_DIR}/aonyx-config-version.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aonyx
        COMPONENT aonyx_util
    )

    # Each component has its own export file because a CMake export file
    # requires all of its targets' files to be installed.
    function(aonyx_install_component component target header_set)
        install(
            TARGETS ${target}
            EXPORT aonyx-${component}-export
            COMPONENT aonyx_${component}
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
            FILE_SET ${header_set}
        )

        install(
            EXPORT aonyx-${component}-export
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aonyx
            NAMESPACE aonyx::
            FILE aonyx-${component}-targets.cmake
            COMPONENT aonyx_${component}
        )
    endfunction()

    aonyx_install_component(util aonyx_util aonyx_util_headers)
    aonyx_install_component(css aonyx_css aonyx_css_headers)
    aonyx_install_component(dom aonyx_dom aonyx_dom_headers)
    aonyx_install_component(http aonyx_http aonyx_http_headers)
    aonyx_install_component(aonyx aonyx aonyx_aggregate_headers)
endif()
