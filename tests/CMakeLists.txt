add_library(catch2_amalgamated STATIC third_party/catch2/catch_amalgamated.cpp)
target_include_directories(catch2_amalgamated PUBLIC third_party/catch2)
target_compile_features(catch2_amalgamated PUBLIC cxx_std_17)

add_executable(vcs_lite_tests
    unit/test_storage_manager.cpp
    unit/test_commit.cpp
    unit/test_file_status.cpp
    unit/test_snapshot.cpp
    unit/test_repository.cpp
    unit/test_cli.cpp
)

target_include_directories(vcs_lite_tests
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/utils
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party/catch2
)

target_link_libraries(vcs_lite_tests
    PRIVATE
        vcs_lite_lib
        catch2_amalgamated
)

set_target_properties(vcs_lite_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/tests
)

add_test(NAME vcs_lite_tests COMMAND vcs_lite_tests)

add_executable(scenario_init_commit_log scenarios/scenario_init_commit_log.cpp)
target_include_directories(scenario_init_commit_log PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/utils)
target_link_libraries(scenario_init_commit_log PRIVATE vcs_lite_lib)
set_target_properties(scenario_init_commit_log PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/tests
)
add_test(NAME scenario_init_commit_log COMMAND scenario_init_commit_log)

add_executable(scenario_status_workflow scenarios/scenario_status_workflow.cpp)
target_include_directories(scenario_status_workflow PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/utils)
target_link_libraries(scenario_status_workflow PRIVATE vcs_lite_lib)
set_target_properties(scenario_status_workflow PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/tests
)
add_test(NAME scenario_status_workflow COMMAND scenario_status_workflow)

add_executable(scenario_checkout_restore scenarios/scenario_checkout_restore.cpp)
target_include_directories(scenario_checkout_restore PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/utils)
target_link_libraries(scenario_checkout_restore PRIVATE vcs_lite_lib)
set_target_properties(scenario_checkout_restore PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/tests
)
add_test(NAME scenario_checkout_restore COMMAND scenario_checkout_restore)
