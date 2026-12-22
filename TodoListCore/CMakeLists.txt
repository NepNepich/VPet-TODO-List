cmake_minimum_required(VERSION 3.14)

project(TodoListCore LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_PREFIX_PATH "C:/Qt/6.12.1/msvc2022_64")
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

if(MSVC)
    add_compile_options(/permissive- /Zc:__cplusplus)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

add_library(TodoListCore SHARED
  TodoListCore_global.h
  todolistcore.cpp
  todolistcore.h
  src/facade.cpp
)

target_link_libraries(TodoListCore PRIVATE 
    Qt6::Core
    Qt6::Widgets
)
target_include_directories(TodoListCore PUBLIC include)
target_compile_definitions(TodoListCore PRIVATE TODOLISTCORE_EXPORTS)

set_target_properties(TodoListCore PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
)

add_executable(TodoListTests main.cpp src/facade.cpp)
target_include_directories(TodoListTests PRIVATE include)
target_compile_definitions(TodoListTests PRIVATE MYCORE_STATIC)
set_target_properties(TodoListTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
)
