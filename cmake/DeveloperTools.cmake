find_program(CLANG_FORMAT clang-format HINTS "${brew_prefix}/opt/llvm/bin")
find_program(CLANG_TIDY clang-tidy HINTS "${brew_prefix}/opt/llvm/bin")

# Only tooling enumerates files. Build targets list their sources explicitly.
set(source_dirs include src examples tests)
foreach(dir IN LISTS source_dirs)
    file(GLOB_RECURSE files CONFIGURE_DEPENDS
        "${dir}/*.cpp" "${dir}/*.hpp" "${dir}/*.tpp" "${dir}/*.h")
    list(APPEND project_files ${files})
endforeach()

if(CLANG_FORMAT)
    add_custom_target(format
        COMMAND "${CLANG_FORMAT}" -i ${project_files}
        VERBATIM)
    add_custom_target(format-check
        COMMAND "${CLANG_FORMAT}" --dry-run --Werror ${project_files}
        VERBATIM)
endif()

if(CLANG_TIDY AND CMAKE_EXPORT_COMPILE_COMMANDS)
    set(tidy_files ${project_files})
    list(FILTER tidy_files INCLUDE REGEX "[.]cpp$")
    if(NOT BUILD_TESTING)
        list(FILTER tidy_files EXCLUDE REGEX "/tests/")
    endif()
    if(NOT CPP_CONTROL_BUILD_EXAMPLES)
        list(FILTER tidy_files EXCLUDE REGEX "/examples/")
    endif()
    # Homebrew LLVM needs an explicit SDK when AppleClang uses its default.
    set(tidy_args -p "${PROJECT_BINARY_DIR}" --quiet)
    if(APPLE AND NOT CMAKE_OSX_SYSROOT)
        execute_process(COMMAND xcrun --show-sdk-path
            OUTPUT_VARIABLE sdk_path OUTPUT_STRIP_TRAILING_WHITESPACE
            COMMAND_ERROR_IS_FATAL ANY)
        list(APPEND tidy_args --extra-arg=-isysroot "--extra-arg=${sdk_path}")
    endif()
    if(tidy_files)
        add_custom_target(tidy
            COMMAND "${CLANG_TIDY}" ${tidy_args} ${tidy_files}
            VERBATIM)
    endif()
endif()

find_package(Doxygen QUIET)
if(Doxygen_FOUND)
    set(DOXYGEN_GENERATE_HTML YES)
    set(DOXYGEN_GENERATE_LATEX NO)
    set(DOXYGEN_USE_MATHJAX YES)
    set(DOXYGEN_HAVE_DOT NO)
    set(DOXYGEN_WARN_IF_UNDOCUMENTED YES)
    set(DOXYGEN_USE_MDFILE_AS_MAINPAGE "${PROJECT_SOURCE_DIR}/README.md")
    doxygen_add_docs(docs README.md include
        COMMENT "Generating API documentation")
else()
    message(STATUS "Doxygen unavailable. Install doxygen and reconfigure to enable docs.")
endif()
