#include <gtest/gtest.h>
#include <stdexcept>
#include "Hall.hpp"

TEST(HallTest, Constructor)
{
    Hall hall(1, "Зал 1", 5, 6, 2);
    EXPECT_EQ(hall.getId(), 1);
    EXPECT_EQ(hall.getName(), "Зал 1");
    EXPECT_EQ(hall.getRows(), 5);
    EXPECT_EQ(hall.getSeatsPerRow(), 6);
    EXPECT_EQ(hall.getVipRows(), 2);
    EXPECT_EQ(hall.getCapacity(), 30);
    EXPECT_EQ(hall.getSeats().size(), 30);
}

TEST(HallTest, InvalidParameters)
{
    EXPECT_THROW(Hall(0, "Зал", 5, 6, 2), std::invalid_argument);
    EXPECT_THROW(Hall(1, "", 5, 6, 2), std::invalid_argument);
    EXPECT_THROW(Hall(1, "Зал", 0, 6, 2), std::invalid_argument);
    EXPECT_THROW(Hall(1, "Зал", 5, 0, 2), std::invalid_argument);
    EXPECT_THROW(Hall(1, "Зал", 5, 6, -1), std::invalid_argument);
    EXPECT_THROW(Hall(1, "Зал", 5, 6, 6), std::invalid_argument);
}

TEST(HallTest, SeatTypes)
{
    Hall hall(1, "Зал 1", 5, 6, 2);
    EXPECT_EQ(hall.getSeat(1, 1).getType(), SeatType::Standard);
    EXPECT_EQ(hall.getSeat(5, 6).getType(), SeatType::VIP);
}

TEST(HallTest, OnlyStandart)
{
    Hall hall(1, "Зал 1", 3, 4, 0);
    for (const Seat& seat : hall.getSeats())
    {
        EXPECT_EQ(seat.getType(), SeatType::Standard);
    }
}

TEST(HallTest, OnlyVIP)
{
    Hall hall(1, "Зал 1", 3, 4, 3);

    for (const Seat& seat : hall.getSeats())
    {
        EXPECT_EQ(seat.getType(), SeatType::VIP);
    }
}

TEST(HallTest, HasSeat)
{
    Hall hall(1, "Зал 1", 5, 6, 2);
    EXPECT_TRUE(hall.hasSeat(1, 1));
    EXPECT_TRUE(hall.hasSeat(5, 6));
    EXPECT_FALSE(hall.hasSeat(6, 1));
    EXPECT_FALSE(hall.hasSeat(1, 7));
}

TEST(HallTest, GetSeat)
{
    Hall hall(1, "Зал 1", 5, 6, 2);
    const Seat& seat = hall.getSeat(2, 3);
    EXPECT_EQ(seat.getRow(), 2);
    EXPECT_EQ(seat.getNumber(), 3);
    EXPECT_EQ(seat.getType(), SeatType::Standard);
}

TEST(HallTest, InvalidSeat)
{
    Hall hall(1, "Зал 1", 5, 6, 2);
    EXPECT_THROW(hall.getSeat(6, 1), std::out_of_range);
    EXPECT_THROW(hall.getSeat(1, 7), std::out_of_range);
}