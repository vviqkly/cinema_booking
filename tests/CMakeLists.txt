include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(cinema_tests

    SeatTest.cpp
    MovieTest.cpp
    HallTest.cpp
    SessionTest.cpp
    TicketTest.cpp
    BookingTest.cpp
    BookingBuilderTest.cpp
    CinemaTest.cpp
)

target_link_libraries(cinema_tests PRIVATE cinema_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(cinema_tests)