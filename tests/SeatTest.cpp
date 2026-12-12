#include <gtest/gtest.h>
#include <stdexcept>
#include <sstream>
#include "Seat.hpp"

TEST(SeatTest, StandardSeat)
{
    Seat seat(6, 7, SeatType::Standard);

    EXPECT_EQ(seat.getRow(), 6);
    EXPECT_EQ(seat.getNumber(), 7);
    EXPECT_EQ(seat.getType(), SeatType::Standard);
}

TEST(SeatTest, VIPSeat)
{
    Seat seat(1, 1, SeatType::VIP);

    EXPECT_EQ(seat.getType(), SeatType::VIP);
}

TEST(SeatTest, InvalidRow)
{
    EXPECT_THROW(Seat(0, 1, SeatType::Standard), std::invalid_argument);
    EXPECT_THROW(Seat(-1, 1, SeatType::Standard), std::invalid_argument);
}

TEST(SeatTest, InvalidNumber)
{
    EXPECT_THROW(Seat(1, 0, SeatType::Standard), std::invalid_argument);
    EXPECT_THROW(Seat(1, -1, SeatType::Standard), std::invalid_argument);
}

TEST(SeatTest, Comparison)
{
    Seat a(1, 2, SeatType::Standard);
    Seat b(1, 2, SeatType::VIP);
    Seat c(2, 2, SeatType::Standard);
    Seat d(1, 3, SeatType::Standard);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
    EXPECT_FALSE(a == d);
}

TEST(SeatTest, Output)
{
    Seat a(1, 2, SeatType::Standard);
    Seat b(3, 4, SeatType::VIP);

    std::ostringstream out1;
    std::ostringstream out2;

    out1 << a;
    out2 << b;

    EXPECT_EQ(out1.str(), "Ряд: 1, место: 2, категория: Standard");
    EXPECT_EQ(out2.str(), "Ряд: 3, место: 4, категория: VIP");
}