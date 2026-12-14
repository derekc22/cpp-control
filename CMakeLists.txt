cmake_minimum_required(VERSION 3.24)
project(cpp_control LANGUAGES CXX)

if(PROJECT_IS_TOP_LEVEL)
    set(CMAKE_CXX_EXTENSIONS OFF)
    include(CTest)
endif()

include(cmake/Dependencies.cmake)

# Keep the target usable before the first implementation file exists.
add_library(control INTERFACE)
add_library(control::control ALIAS control)
target_compile_features(control INTERFACE cxx_std_20)
target_include_directories(control INTERFACE "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>")
target_link_libraries(control INTERFACE Eigen3::Eigen PkgConfig::CppAD SLICOT::slicot)

option(CPP_CONTROL_BUILD_EXAMPLES "Build example programs" ${PROJECT_IS_TOP_LEVEL})
if(CPP_CONTROL_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(PROJECT_IS_TOP_LEVEL AND BUILD_TESTING)
    add_subdirectory(tests)
endif()

if(PROJECT_IS_TOP_LEVEL)
    include(cmake/DeveloperTools.cmake)
endif()
