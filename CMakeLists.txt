cmake_minimum_required(VERSION 3.29)
project(testProj)

set(CMAKE_CXX_STANDARD 20)

add_executable(testProj main.cpp
        MenuItem.cpp
        DynamicArrayList.cpp
        Order.cpp
        Queue.cpp
        Stack.cpp)
