cmake_minimum_required(VERSION 3.23)
project(learn_cpp_internals)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(${PROJECT_NAME}
        include/smart_pointers/shared_pointer.h
        include/smart_pointers/control_box.h
        include/smart_pointers/weak_pointer.h
        src/main.cpp)

target_include_directories(${PROJECT_NAME} INTERFACE include)