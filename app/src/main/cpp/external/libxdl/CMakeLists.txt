cmake_minimum_required(VERSION 3.22.1)
project("xdl")

# Build xdl as a static library
add_library(xdl STATIC
    source/xdl.c
)

target_include_directories(xdl PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(xdl
    log
    dl
)
