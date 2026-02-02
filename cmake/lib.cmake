pkg_check_modules(URING REQUIRED liburing)
if(NOT URING_FOUND)
  message(FATAL_ERROR "failed to find liburing on system")
endif()

file(GLOB LIB_SRC "src/*.cpp")
add_library(debtr SHARED ${LIB_SRC})
include_directories(src/)

target_link_libraries(debtr PRIVATE ${URING_LDFLAGS})
target_compile_options(debtr PRIVATE ${URING_CFLAGS})

