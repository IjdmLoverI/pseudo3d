cmake_minimum_required(VERSION 3.16)
project(pseudo3d CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(PSEUDO3D_WERROR "Treat compiler warnings as errors" OFF)
if(MSVC)
  add_compile_options(/W4)
  if(PSEUDO3D_WERROR)
    add_compile_options(/WX)
  endif()
else()
  add_compile_options(-Wall -Wextra)
  if(PSEUDO3D_WERROR)
    add_compile_options(-Werror)
  endif()
endif()

# Maze rules, ray casting and the text picture. No console calls in here.
add_library(pseudo3d_core src/maze.cpp)
target_include_directories(pseudo3d_core PUBLIC src)

enable_testing()
add_executable(pseudo3d_tests tests/test_maze.cpp)
target_link_libraries(pseudo3d_tests PRIVATE pseudo3d_core)
add_test(NAME pseudo3d_tests COMMAND pseudo3d_tests)

# The playable game uses the Windows console.
if(WIN32)
  add_executable(pseudo3d src/main.cpp)
  target_link_libraries(pseudo3d PRIVATE pseudo3d_core)
endif()
