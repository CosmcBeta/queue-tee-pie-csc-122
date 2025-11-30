cmake_minimum_required(VERSION 3.24)

project(queue_tee_pie)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

Include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)

FetchContent_MakeAvailable(Catch2)

add_executable(queue_test tests/queue_test.cpp src/queue.cpp src/cutie.cpp src/bunny.cpp src/kitty.cpp src/puppy.cpp)
add_executable(main main.cpp src/queue.cpp src/cutie.cpp src/bunny.cpp src/kitty.cpp src/puppy.cpp)

target_link_libraries(queue_test PRIVATE Catch2::Catch2WithMain)
