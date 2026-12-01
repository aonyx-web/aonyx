cmake_minimum_required(VERSION 3.23)

project(aonyx VERSION 0.1.2 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(
    AONYX_BUILD_EXAMPLES
    "Build the example executable"
    ${PROJECT_IS_TOP_LEVEL}
)
option(
    AONYX_INSTALL
    "Generate install and package-config rules"
    ${PROJECT_IS_TOP_LEVEL}
)
option(AONYX_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})

file(
    GLOB_RECURSE AONYX_PUBLIC_HEADERS
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/*.ipp
)
file(
    GLOB_RECURSE AONYX_PRIVATE_HEADERS
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp
)
file(
    GLOB_RECURSE AONYX_SOURCES
    CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
)

add_library(aonyx)

set_target_properties(aonyx PROPERTIES DEBUG_POSTFIX d)

target_sources(
    aonyx
    PUBLIC
        FILE_SET aonyx_public_headers
            TYPE HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include
            FILES ${AONYX_PUBLIC_HEADERS}
    PRIVATE
        FILE_SET aonyx_private_headers
            TYPE HEADERS
            BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/src
            FILES ${AONYX_PRIVATE_HEADERS}
    PRIVATE ${AONYX_SOURCES}
)

find_package(Boost CONFIG REQUIRED COMPONENTS asio beast url)
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json REQUIRED)

target_link_libraries(
    aonyx
    PUBLIC nlohmann_json::nlohmann_json
    PRIVATE Boost::asio Boost::beast Boost::url OpenSSL::SSL OpenSSL::Crypto
)

target_compile_features(aonyx PUBLIC cxx_std_23)

add_library(aonyx::aonyx ALIAS aonyx)

if(AONYX_BUILD_EXAMPLES)
    add_executable(example examples/main.cpp)

    target_link_libraries(example PRIVATE aonyx::aonyx)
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

    install(
        FILES
            ${CMAKE_CURRENT_BINARY_DIR}/aonyx-config.cmake
            ${CMAKE_CURRENT_BINARY_DIR}/aonyx-config-version.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aonyx
    )

    install(
        TARGETS aonyx
        EXPORT aonyx-export
        FILE_SET aonyx_public_headers
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    )

    install(
        EXPORT aonyx-export
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/aonyx
        NAMESPACE aonyx::
        FILE aonyx-targets.cmake
    )
endif()
