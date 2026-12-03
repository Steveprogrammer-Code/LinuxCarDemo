cmake_minimum_required(VERSION 3.10)

project(MyThreadPool)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(thread_pool_test
    src/thread_pool_test.cpp
    src/main.cpp
)

find_package(Threads REQUIRED)

target_link_libraries(thread_pool_test Threads::Threads)
