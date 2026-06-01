include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

function(add_tt_test test_name source_file)
    add_executable(${test_name} ${source_file})
    target_link_libraries(${test_name} PRIVATE timetracker_core GTest::gtest_main)
    target_include_directories(${test_name} PRIVATE ${CMAKE_SOURCE_DIR}/include)
    add_test(NAME ${test_name} COMMAND ${test_name})
endfunction()

add_tt_test(test_task test_task.cpp)
add_tt_test(test_taskmanager test_taskmanager.cpp)
add_tt_test(test_statistics test_statistics.cpp)
add_tt_test(test_reports test_reports.cpp)
add_tt_test(test_authmanager test_authmanager.cpp)
