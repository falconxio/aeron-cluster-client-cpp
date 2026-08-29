find_package(GTest REQUIRED)

add_executable(aeron-cluster-tests
    unit/test_config.cpp
    unit/test_order_types.cpp
    unit/test_logging.cpp
    test_commit_resume.cpp
)

target_link_libraries(aeron-cluster-tests
    PRIVATE
        aeron-cluster-cpp
        GTest::gtest_main
        GTest::gmock
)

include(GoogleTest)
gtest_discover_tests(aeron-cluster-tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    PROPERTIES
        ENVIRONMENT "AERON_DIR=${CMAKE_BINARY_DIR}/test_aeron"
)
