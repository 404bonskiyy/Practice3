cmake_minimum_required(VERSION 3.10)
project(CreditSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES "src/*.cpp")
add_executable(credit_system ${SOURCES})
target_include_directories(credit_system PRIVATE include)
