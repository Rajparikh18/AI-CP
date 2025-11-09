cmake_minimum_required(VERSION 3.15)
project(True3DHexGame VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Console version (NO graphics, works immediately!)
add_executable(HexGame_Console
    src/main_console.cpp
    src/core/HexGrid3D.cpp
    src/ai/AI3D.cpp
    src/ai/PathSearch3D.cpp
)

target_include_directories(HexGame_Console PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Compiler warnings
if(MSVC)
    target_compile_options(HexGame_Console PRIVATE /W4)
else()
    target_compile_options(HexGame_Console PRIVATE -Wall -Wextra -Wpedantic)
endif()

message(STATUS "==============================================")
message(STATUS "  TRUE 3D HEX GAME - Console Version")
message(STATUS "==============================================")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Output: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
message(STATUS "==============================================")
