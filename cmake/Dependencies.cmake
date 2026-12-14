# Homebrew's SLICOT links to keg-only OpenBLAS. Avoid mixing it with Accelerate.
if(APPLE)
    find_program(BREW_EXECUTABLE brew)
    if(BREW_EXECUTABLE)
        execute_process(COMMAND "${BREW_EXECUTABLE}" --prefix
            OUTPUT_VARIABLE brew_prefix OUTPUT_STRIP_TRAILING_WHITESPACE
            COMMAND_ERROR_IS_FATAL ANY)
        list(APPEND CMAKE_PREFIX_PATH "${brew_prefix}" "${brew_prefix}/opt/openblas")
        if(NOT DEFINED BLA_VENDOR AND EXISTS "${brew_prefix}/opt/slicot")
            set(BLA_VENDOR OpenBLAS)
        endif()
    endif()
endif()

find_package(Eigen3 CONFIG REQUIRED)
if(Eigen3_VERSION VERSION_LESS 3.4)
    message(FATAL_ERROR "cpp-control requires Eigen 3.4 or newer")
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(CppAD REQUIRED IMPORTED_TARGET cppad)

# SLICOT's config also resolves BLAS and LAPACK.
find_package(SLICOT CONFIG REQUIRED)
