find_package(Boost CONFIG REQUIRED COMPONENTS unit_test_framework)

add_executable(aonyx_tests
    main.cpp
    test_version.cpp
    test_dom.cpp
    test_css.cpp
    test_util.cpp
    test_util_literal.cpp
    test_util_handler.cpp
    test_http.cpp
)

target_link_libraries(aonyx_tests PRIVATE aonyx::aonyx Boost::unit_test_framework)

add_test(NAME AonyxTests COMMAND aonyx_tests)
