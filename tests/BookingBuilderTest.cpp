#include <gtest/gtest.h>
#include <stdexcept>
#include "Cinema.hpp"
#include "BookingBuilder.hpp"

class BookingBuilderTest : public ::testing::Test
{
protected:
    Cinema cinema;
    BookingBuilder builder{ cinema };

    int movieId;
    int hallId;
    int sessionId;

    void SetUp() override
    {
        movieId = cinema.addMovie("Фильм", "Драма", 120, 12, "");
        hallId = cinema.addHall("Зал 1", 5, 6, 2);
        sessionId = cinema.addSession(movieId, hallId, "2026-12-15", 720);
    }
};

TEST_F(BookingBuilderTest, Constructor)
{
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 0);
}

TEST_F(BookingBuilderTest, InvalidName)
{
    EXPECT_THROW(builder.setCustomerName(""), std::invalid_argument);
}

TEST_F(BookingBuilderTest, InvalidSession)
{
    EXPECT_THROW(builder.setSession(999), std::out_of_range);
}

TEST_F(BookingBuilderTest, CancelledSession)
{
    cinema.cancelSession(sessionId);
    EXPECT_THROW(builder.setSession(sessionId), std::logic_error);
}

TEST_F(BookingBuilderTest, NoSession)
{
    EXPECT_THROW(builder.addSeat(1, 1, TicketType::Standard), std::logic_error);
    EXPECT_THROW(builder.build(), std::logic_error);
}

TEST_F(BookingBuilderTest, AddSeat)
{
    builder.setSession(sessionId);
    builder.addSeat(1, 1, TicketType::Standard);
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 500);
    builder.addSeat(1, 2, TicketType::Student);
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 900);
    builder.addSeat(5, 1, TicketType::Child);
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 1300);
}

TEST_F(BookingBuilderTest, InvalidSeat)
{
    builder.setSession(sessionId);
    EXPECT_THROW(builder.addSeat(6, 1, TicketType::Standard), std::out_of_range);
    EXPECT_THROW(builder.addSeat(1, 7, TicketType::Standard), std::out_of_range);
}

TEST_F(BookingBuilderTest, DuplicateSeat)
{
    builder.setSession(sessionId);
    builder.addSeat(1, 1, TicketType::Standard);
    EXPECT_THROW(builder.addSeat(1, 1, TicketType::Student), std::logic_error);
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 500);
}

TEST_F(BookingBuilderTest, RemoveSeat)
{
    builder.setSession(sessionId);
    builder.addSeat(1, 2, TicketType::Student);
    builder.removeSeat(1, 2);
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 0);
    EXPECT_THROW(builder.removeSeat(1, 2), std::logic_error);
}

TEST_F(BookingBuilderTest, ChangeSession)
{
    int secondId = cinema.addSession(movieId, hallId, "2026-12-15", 1200);
    builder.setSession(sessionId);
    builder.addSeat(1, 1, TicketType::Standard);
    builder.setSession(sessionId);
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 500);
    builder.setSession(secondId);
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 0);
    builder.addSeat(1, 1, TicketType::Standard);
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 600);
}

TEST_F(BookingBuilderTest, Build)
{
    builder.setCustomerName("Вика");
    builder.setSession(sessionId);
    builder.addSeat(1, 1, TicketType::Standard);
    builder.addSeat(1, 2, TicketType::Student);
    EXPECT_TRUE(cinema.isSeatAvailable(sessionId, 1, 1));
    int bookingId = builder.build();
    const Booking& booking = cinema.findBooking(bookingId);
    EXPECT_EQ(booking.getCustomerName(), "Вика");
    EXPECT_EQ(booking.getSessionId(), sessionId);
    EXPECT_EQ(booking.getTicketCount(), 2);
    EXPECT_DOUBLE_EQ(booking.getTotalPrice(), 900);
    EXPECT_FALSE(cinema.isSeatAvailable(sessionId, 1, 1));
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 0);
    EXPECT_THROW(builder.build(), std::logic_error);
}

TEST_F(BookingBuilderTest, OccupiedSeat)
{
    builder.setCustomerName("Вика");
    builder.setSession(sessionId);
    builder.addSeat(1, 1, TicketType::Standard);
    builder.build();
    builder.setSession(sessionId);
    EXPECT_THROW(builder.addSeat(1, 1, TicketType::Standard), std::logic_error);
}

TEST_F(BookingBuilderTest, Reset)
{
    builder.setCustomerName("Вика");
    builder.setSession(sessionId);
    builder.addSeat(1, 1, TicketType::Standard);
    builder.reset();
    EXPECT_DOUBLE_EQ(builder.getTotalPrice(), 0);
    EXPECT_THROW(builder.build(), std::logic_error);
    EXPECT_THROW(builder.addSeat(1, 1, TicketType::Standard), std::logic_error);
    builder.setSession(sessionId);
    builder.addSeat(1, 1, TicketType::Standard);
    EXPECT_THROW(builder.build(), std::invalid_argument);
}