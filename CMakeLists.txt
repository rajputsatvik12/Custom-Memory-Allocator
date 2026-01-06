cmake_minimum_required(VERSION 3.10)
project(MemoryAllocator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(memory_allocator
    main.cpp
    src/allocator.cpp 
    src/block.cpp 
    src/freelist.cpp 
)

target_include_directories(memory_allocator PRIVATE 
    include
)
