cmake_minimum_required(VERSION 3.10)
project(PubUpgraded)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)
include_directories(../../threadPool/include)

add_executable(PubServer
    src/main.cpp
    src/Epoll.cpp
    src/TcpServer.cpp
    ../threadPool/src/thread_pool_test.cpp
 )

find_package(Threads REQUIRED)
target_link_libraries(PubServer Threads::Threads)
