
cmake_minimum_required(VERSION 3.20)

project(CS401_Labs)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Lab01 lab01/src/main.cpp)
add_executable(Lab02 lab02/src/main.cpp)
add_executable(Lab03 lab03/src/main.cpp)
add_executable(Lab04 lab04/src/main.cpp)
add_executable(Lab05 lab05/src/main.cpp)
add_executable(Lab06 lab06/src/main.cpp)
add_executable(Lab07 lab07/src/main.cpp)
add_executable(Lab08 lab08/src/main.cpp)
add_executable(Lab09 lab09/src/main.cpp)
add_executable(Lab10 lab10/src/main.cpp)
add_executable(Lab11 lab11/src/main.cpp)
configure_file(lab11/data/roads.csv roads.csv COPYONLY)
add_executable(Lab12 lab12/src/main.cpp)