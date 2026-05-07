cmake_minimum_required(VERSION 3.18)

project(cmake_pybind11_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Python REQUIRED COMPONENTS Interpreter Development.Module)
find_package(pybind11 REQUIRED)

pybind11_add_module(cmake_util
    multiply.cpp
)

target_include_directories(cmake_util PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../pybind11_tutorial/cpp_util
)