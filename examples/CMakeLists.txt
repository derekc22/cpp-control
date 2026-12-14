add_executable(control_example main.cpp)
target_link_libraries(control_example PRIVATE control::control)

add_custom_target(run
    COMMAND control_example
    DEPENDS control_example
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
    USES_TERMINAL
)
