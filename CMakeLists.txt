cmake_minimum_required(VERSION 3.16)
project(CricketPro LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use a system raylib if available, otherwise download and build it.
find_package(raylib 5.0 QUIET)
if (NOT raylib_FOUND)
  include(FetchContent)
  FetchContent_Declare(raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(raylib)
endif()

add_executable(cricket-pro src/main.cpp src/helpers.cpp)
target_link_libraries(cricket-pro PRIVATE raylib)
if (WIN32)
  target_link_libraries(cricket-pro PRIVATE opengl32 gdi32 winmm)
endif()
