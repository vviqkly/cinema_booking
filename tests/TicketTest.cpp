#include <gtest/gtest.h>
#include <stdexcept>
#include <sstream>
#include "Ticket.hpp"

TEST(TicketTest, Constructor)
{
    Seat seat(2, 3, SeatType::Standard);
    Ticket ticket(1, 2, seat, TicketType::Student, 400);
    EXPECT_EQ(ticket.getId(), 1);
    EXPECT_EQ(ticket.getSessionId(), 2);
    EXPECT_EQ(ticket.getSeat(), seat);
    EXPECT_EQ(ticket.getType(), TicketType::Student);
    EXPECT_DOUBLE_EQ(ticket.getPrice(), 400);
}

TEST(TicketTest, InvalidId)
{
    Seat seat(1, 1, SeatType::Standard);
    EXPECT_THROW(Ticket(0, 1, seat, TicketType::Standard, 500), std::invalid_argument);
    EXPECT_THROW(Ticket(1, 0, seat, TicketType::Standard, 500), std::invalid_argument);
}

TEST(TicketTest, InvalidPrice)
{
    Seat seat(1, 1, SeatType::Standard);
    EXPECT_THROW(Ticket(1, 1, seat, TicketType::Standard, 0), std::invalid_argument);
    EXPECT_THROW(Ticket(1, 1, seat, TicketType::Standard, -100), std::invalid_argument);
}

TEST(TicketTest, InvalidType)
{
    Seat seat(1, 1, SeatType::Standard);
    EXPECT_THROW(Ticket(1, 1, seat, static_cast<TicketType>(3), 500), std::invalid_argument);
}

TEST(TicketTest, CalculatePrice)
{
    EXPECT_DOUBLE_EQ(Ticket::calculatePrice(500, TicketType::Standard), 500);
    EXPECT_DOUBLE_EQ(Ticket::calculatePrice(500, TicketType::Student), 400);
    EXPECT_DOUBLE_EQ(Ticket::calculatePrice(500, TicketType::Child), 250);
}

TEST(TicketTest, InvalidCalculatePrice)
{
    EXPECT_THROW(Ticket::calculatePrice(0, TicketType::Standard), std::invalid_argument);
    EXPECT_THROW(Ticket::calculatePrice(-100, TicketType::Standard), std::invalid_argument);
    EXPECT_THROW(Ticket::calculatePrice(500, static_cast<TicketType>(3)), std::invalid_argument);
}

TEST(TicketTest, Output)
{
    Seat seat(1, 2, SeatType::Standard);
    Ticket a(1, 1, seat, TicketType::Standard, 500);
    Ticket b(2, 1, seat, TicketType::Student, 400);
    Ticket c(3, 1, seat, TicketType::Child, 250);
    std::ostringstream out1;
    std::ostringstream out2;
    std::ostringstream out3;

    out1 << a;
    out2 << b;
    out3 << c;
    EXPECT_EQ(out1.str(), "Билет 1, ряд 1, место 2, категория: обычный, стоимость: 500 р.");
    EXPECT_EQ(out2.str(), "Билет 2, ряд 1, место 2, категория: студенческий, стоимость: 400 р.");
    EXPECT_EQ(out3.str(), "Билет 3, ряд 1, место 2, категория: детский, стоимость: 250 р.");
}