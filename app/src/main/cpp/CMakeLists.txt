cmake_minimum_required(VERSION 3.22.1)
project("nerzypatch")

# ---- External Dependencies ----
# libcxx: bundled LLVM C++ standard library (prebuilt static)
set(LIBCXX_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/libcxx)
set(LIBCXX_LIB_DIR ${LIBCXX_DIR}/libs/${ANDROID_ABI})

# xdl: Android dynamic linker helper
set(XDL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external/libxdl)
add_subdirectory(${XDL_DIR} ${CMAKE_BINARY_DIR}/xdl)

# ---- Main Module ----
add_library(nerzypatch SHARED nerZy_patch.cpp)

# Include paths
target_include_directories(nerzypatch PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}                                  # zygisk.hpp
    ${XDL_DIR}/include                                           # xdl.h
    ${LIBCXX_DIR}/include                                        # libc++ headers
)

# Link dependencies
target_link_libraries(nerzypatch
    xdl              # xdl library
    log              # Android log
    dl               # dynamic linker
)

# Link bundled libc++ static libraries if available
if(EXISTS "${LIBCXX_LIB_DIR}/libc++_static.a")
    target_link_libraries(nerzypatch
        "${LIBCXX_LIB_DIR}/libc++_static.a"
    )
endif()
if(EXISTS "${LIBCXX_LIB_DIR}/libc++abi.a")
    target_link_libraries(nerzypatch
        "${LIBCXX_LIB_DIR}/libc++abi.a"
    )
endif()
