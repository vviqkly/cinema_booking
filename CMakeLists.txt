cmake_minimum_required(VERSION 3.21)
project(CinemaBooking)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 6.2 REQUIRED COMPONENTS Core Sql Widgets)

add_library(cinema_core STATIC
    src/Seat.cpp
    src/Movie.cpp
    src/Hall.cpp
    src/Session.cpp
    src/Ticket.cpp
    src/Booking.cpp
    src/Cinema.cpp
    src/BookingBuilder.cpp
    src/Database.cpp
)

target_include_directories(cinema_core PUBLIC include)

target_link_libraries(cinema_core PUBLIC
    Qt6::Core
    Qt6::Sql
)

add_executable(cinema
    src/main_gui.cpp
    src/Gui.cpp
)

target_link_libraries(cinema PRIVATE
    cinema_core
    Qt6::Widgets
)

add_executable(cinema_console src/main.cpp)

target_link_libraries(cinema_console PRIVATE cinema_core)

option(BUILD_TESTS "Build tests" OFF)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()