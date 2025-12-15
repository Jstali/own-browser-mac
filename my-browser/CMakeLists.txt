cmake_minimum_required(VERSION 3.16)
project(MyBrowser LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Paths
set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")
set(CEF_ROOT "${CMAKE_SOURCE_DIR}/third_party/cef")

# Add the CEF CMake directory to the module path
list(APPEND CMAKE_MODULE_PATH "${CEF_ROOT}/cmake")

# Find and configure CEF
find_package(CEF REQUIRED)

# Include directories
include_directories(
    "${CEF_ROOT}"
    "${SRC_DIR}"
)

# Source files
file(GLOB_RECURSE SRC_FILES
    ${SRC_DIR}/*.cpp
    ${SRC_DIR}/*.h
)

# CEF library setup
if(APPLE)
    # macOS specific setup
    set(CEF_BINARIES
        ${CEF_ROOT}/Release/Chromium Embedded Framework.framework
    )
endif()

add_executable(MyBrowser ${SRC_FILES})

# Link CEF
target_link_libraries(MyBrowser PRIVATE ${CEF_LIBRARIES})
