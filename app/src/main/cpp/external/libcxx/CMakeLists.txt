cmake_minimum_required(VERSION 3.22.1)
project("cxx_stl")

# libcxx is provided as prebuilt static libraries (.a files)
# We create an IMPORTED target so CMake can link against them.

set(LIBCXX_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libs/${ANDROID_ABI})

# Verify the prebuilt exists
if(NOT EXISTS "${LIBCXX_LIB_DIR}/libc++_static.a")
    message(WARNING "libc++_static.a not found for ${ANDROID_ABI} at ${LIBCXX_LIB_DIR}")
endif()

# Create imported static library target
add_library(cxx_stl STATIC IMPORTED)
set_target_properties(cxx_stl PROPERTIES
    IMPORTED_LOCATION "${LIBCXX_LIB_DIR}/libc++_static.a"
)

# Also provide c++abi if available
if(EXISTS "${LIBCXX_LIB_DIR}/libc++abi.a")
    add_library(cxxabi STATIC IMPORTED)
    set_target_properties(cxxabi PROPERTIES
        IMPORTED_LOCATION "${LIBCXX_LIB_DIR}/libc++abi.a"
    )
endif()

# Public headers
target_include_directories(cxx_stl INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
