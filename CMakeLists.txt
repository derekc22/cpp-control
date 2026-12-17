cmake_minimum_required(VERSION 3.24)
project(cpp_control LANGUAGES CXX)

if(PROJECT_IS_TOP_LEVEL)
    set(CMAKE_CXX_EXTENSIONS OFF)
    include(CTest)
endif()

include(cmake/Dependencies.cmake)

file(GLOB_RECURSE control_sources CONFIGURE_DEPENDS "src/*.cpp")
add_library(control ${control_sources})
add_library(control::control ALIAS control)
target_compile_features(control PUBLIC cxx_std_20)
target_include_directories(control PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>")
target_link_libraries(control PUBLIC Eigen3::Eigen PkgConfig::CppAD SLICOT::slicot)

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
