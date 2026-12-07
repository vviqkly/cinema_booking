cmake_minimum_required(VERSION 3.14)
project(CinemaBooking)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_library(cinema_core STATIC
    src/Seat.cpp
    src/Movie.cpp
    src/Hall.cpp
)

target_include_directories(cinema_core PUBLIC include)

add_executable(cinema src/main.cpp)

target_link_libraries(cinema PRIVATE cinema_core)

option(BUILD_TESTS "Build tests" OFF)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()