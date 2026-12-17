find_package(GTest CONFIG REQUIRED)
include(GoogleTest)

file(GLOB_RECURSE test_sources CONFIGURE_DEPENDS "*.cpp")
add_executable(dependency_smoke ${test_sources})
target_link_libraries(dependency_smoke PRIVATE control::control GTest::gtest_main)
gtest_discover_tests(dependency_smoke)
