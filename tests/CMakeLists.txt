find_package(GTest CONFIG REQUIRED)
include(GoogleTest)

add_executable(dependency_smoke dependencies.cpp)
target_link_libraries(dependency_smoke PRIVATE control::control GTest::gtest_main)
gtest_discover_tests(dependency_smoke)
