cmake_minimum_required(VERSION 4.4)
project(Mini_Database_Engine)

set(CMAKE_CXX_STANDARD 20)

add_executable(Mini_Database_Engine main.cpp
        Record.h
        Record.cpp)
