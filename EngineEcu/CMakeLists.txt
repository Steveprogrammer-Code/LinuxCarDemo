cmake_minimum_required(VERSION 3.10)
project(EngineEcu)
set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(EngineEcu
    src/CarEngine.cpp
    src/CarEngineMain.cpp
)

find_package(Threads REQUIRED)
target_link_libraries(EngineEcu  Threads::Threads)


