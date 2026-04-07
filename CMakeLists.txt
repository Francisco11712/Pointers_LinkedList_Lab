cmake_minimum_required(VERSION 4.0)
project(Pointers_LinkedList_Lab)

set(CMAKE_CXX_STANDARD 20)

add_executable(Pointers_LinkedList_Lab main.cpp
        Inventory.cpp
        Book.cpp
        Book.h
        Inventory.h)
