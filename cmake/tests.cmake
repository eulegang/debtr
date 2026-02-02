pkg_check_modules(GTEST REQUIRED gtest)
if(NOT GTEST_FOUND)
  message(FATAL_ERROR "failed to find gtest on system")
endif()
enable_testing()

file(GLOB TEST_SRC "tests/*.cpp")

add_executable(tests ${TEST_SRC} tests/main.cpp $<FILTER:${EXEC_SRC},EXCLUDE,main.cpp>)

target_link_libraries(tests PRIVATE debtr)
target_link_libraries(tests PRIVATE ${GTEST_LDFLAGS})
target_compile_options(tests PRIVATE ${GTEST_CFLAGS})

add_test(tests tests)
