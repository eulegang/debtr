cmake_minimum_required(VERSION 3.10)
project(debtr 
  LANGUAGES CXX
  VERSION 0.1.0
  DESCRIPTION "a io_uring interface"
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)

include(cmake/lib.cmake)
include(cmake/tests.cmake)
# include(cmake/install.cmake)
