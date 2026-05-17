# CMake generated Testfile for 
# Source directory: D:/TimeTracker_Qt_tests/tests
# Build directory: D:/TimeTracker_Qt_tests/build/Desktop_Qt_shared_MinGW_w64_MINGW64_MSYS2-Debug/tests
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[test_task]=] "D:/TimeTracker_Qt_tests/build/Desktop_Qt_shared_MinGW_w64_MINGW64_MSYS2-Debug/tests/test_task.exe")
set_tests_properties([=[test_task]=] PROPERTIES  _BACKTRACE_TRIPLES "D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;14;add_test;D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;17;add_tt_test;D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;0;")
add_test([=[test_taskmanager]=] "D:/TimeTracker_Qt_tests/build/Desktop_Qt_shared_MinGW_w64_MINGW64_MSYS2-Debug/tests/test_taskmanager.exe")
set_tests_properties([=[test_taskmanager]=] PROPERTIES  _BACKTRACE_TRIPLES "D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;14;add_test;D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;18;add_tt_test;D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;0;")
add_test([=[test_statistics]=] "D:/TimeTracker_Qt_tests/build/Desktop_Qt_shared_MinGW_w64_MINGW64_MSYS2-Debug/tests/test_statistics.exe")
set_tests_properties([=[test_statistics]=] PROPERTIES  _BACKTRACE_TRIPLES "D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;14;add_test;D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;19;add_tt_test;D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;0;")
add_test([=[test_reports]=] "D:/TimeTracker_Qt_tests/build/Desktop_Qt_shared_MinGW_w64_MINGW64_MSYS2-Debug/tests/test_reports.exe")
set_tests_properties([=[test_reports]=] PROPERTIES  _BACKTRACE_TRIPLES "D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;14;add_test;D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;20;add_tt_test;D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;0;")
add_test([=[test_authmanager]=] "D:/TimeTracker_Qt_tests/build/Desktop_Qt_shared_MinGW_w64_MINGW64_MSYS2-Debug/tests/test_authmanager.exe")
set_tests_properties([=[test_authmanager]=] PROPERTIES  _BACKTRACE_TRIPLES "D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;14;add_test;D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;21;add_tt_test;D:/TimeTracker_Qt_tests/tests/CMakeLists.txt;0;")
subdirs("../_deps/googletest-build")
