cmake_minimum_required(VERSION 3.20)
project(FallingSand LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

include(FetchContent)
FetchContent_Declare(raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 5.5)
FetchContent_MakeAvailable(raylib)

add_executable(fallingsand
  src/main.cpp
  src/Particle.cpp
  src/Factory.cpp)
enable_testing()
add_test(NAME run COMMAND FallingSandPP)
target_link_libraries(fallingsand raylib)
