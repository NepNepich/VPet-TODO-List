cmake_minimum_required(VERSION 3.14)

project(TodoListCore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

if(MSVC)
    add_compile_options(/permissive- /Zc:__cplusplus /utf-8)
endif()

add_library(TodoListCore SHARED
    include/todoabi.h src/facade.cpp
    include/taskitem.h src/taskitem.cpp
    include/tasklist.h src/tasklist.cpp
    include/tasklistconverter.h src/tasklistconverter.cpp
    include/texthelpers.h src/texthelpers.cpp
)

target_include_directories(TodoListCore PUBLIC include)
target_compile_definitions(TodoListCore PRIVATE TODOLISTCORE_EXPORTS)

set_target_properties(TodoListCore PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
)

add_executable(TodoListTests
    main.cpp
    src/taskitem.cpp
    src/tasklist.cpp
    src/tasklistconverter.cpp
    src/texthelpers.cpp
    src/facade.cpp
)
target_include_directories(TodoListTests PRIVATE include)
target_compile_definitions(TodoListTests PRIVATE TODOLISTCORE_STATIC)
set_target_properties(TodoListTests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/$<CONFIG>"
)
