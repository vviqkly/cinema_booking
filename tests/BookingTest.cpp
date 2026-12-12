#include <gtest/gtest.h>
#include <stdexcept>
#include <sstream>
#include "Booking.hpp"

TEST(BookingTest, Constructor)
{
    Ticket ticket(1, 1, Seat(1, 2, SeatType::Standard), TicketType::Standard, 500);
    Booking booking(1, "Вика", 1, { ticket });
    EXPECT_EQ(booking.getId(), 1);
    EXPECT_EQ(booking.getCustomerName(), "Вика");
    EXPECT_EQ(booking.getSessionId(), 1);
    EXPECT_EQ(booking.getTickets().size(), 1);
    EXPECT_EQ(booking.getTickets()[0].getId(), 1);
    EXPECT_EQ(booking.getStatus(), BookingStatus::Active);
    EXPECT_TRUE(booking.isActive());
}

TEST(BookingTest, InvalidId)
{
    Ticket ticket(1, 1, Seat(1, 2, SeatType::Standard), TicketType::Standard, 500);
    EXPECT_THROW(Booking(0, "Вика", 1, { ticket }), std::invalid_argument);
    EXPECT_THROW(Booking(1, "Вика", 0, { ticket }), std::invalid_argument);
}

TEST(BookingTest, InvalidName)
{
    Ticket ticket(1, 1, Seat(1, 2, SeatType::Standard), TicketType::Standard, 500);
    EXPECT_THROW(Booking(1, "", 1, { ticket }), std::invalid_argument);
}

TEST(BookingTest, EmptyTickets)
{
    EXPECT_THROW(Booking(1, "Вика", 1, {}), std::invalid_argument);
}

TEST(BookingTest, InvalidStatus)
{
    Ticket ticket(1, 1, Seat(1, 2, SeatType::Standard), TicketType::Standard, 500);
    EXPECT_THROW(Booking(1, "Вика", 1, { ticket }, static_cast<BookingStatus>(2)), std::invalid_argument);
}

TEST(BookingTest, DifferentSessions)
{
    Ticket a(1, 1, Seat(1, 2, SeatType::Standard), TicketType::Standard, 500);
    Ticket b(2, 2, Seat(1, 3, SeatType::Standard), TicketType::Student, 400);
    EXPECT_THROW(Booking(1, "Вика", 1, { a, b }), std::invalid_argument);
}

TEST(BookingTest, DuplicateSeat)
{
    Ticket a(1, 1, Seat(1, 2, SeatType::Standard), TicketType::Standard, 500);
    Ticket b(2, 1, Seat(1, 2, SeatType::Standard), TicketType::Student, 400);
    EXPECT_THROW(Booking(1, "Вика", 1, { a, b }), std::invalid_argument);
}

TEST(BookingTest, DuplicateTicketId)
{
    Ticket a(1, 1, Seat(1, 2, SeatType::Standard), TicketType::Standard, 500);
    Ticket b(1, 1, Seat(1, 3, SeatType::Standard), TicketType::Student, 400);
    EXPECT_THROW(Booking(1, "Вика", 1, { a, b }), std::invalid_argument);
}

TEST(BookingTest, TotalPrice)
{
    Ticket a(1, 1, Seat(1, 2, SeatType::Standard), TicketType::Standard, 500);
    Ticket b(2, 1, Seat(1, 3, SeatType::Standard), TicketType::Student, 400);
    Ticket c(3, 1, Seat(5, 1, SeatType::VIP), TicketType::Child, 400);
    Booking booking(1, "Вика", 1, { a, b, c });
    EXPECT_EQ(booking.getTicketCount(), 3);
    EXPECT_DOUBLE_EQ(booking.getTotalPrice(), 1300);
}

TEST(BookingTest, Cancel)
{
    Ticket ticket(1, 1, Seat(1, 2, SeatType::Standard), TicketType::Standard, 500);
    Booking booking(1, "Вика", 1, { ticket });
    EXPECT_TRUE(booking.isActive());
    booking.cancel();
    EXPECT_FALSE(booking.isActive());
    EXPECT_EQ(booking.getStatus(), BookingStatus::Cancelled);

    EXPECT_THROW(booking.cancel(), std::logic_error);
}

TEST(BookingTest, Output)
{
    Ticket ticket(1, 1, Seat(1, 2, SeatType::Standard), TicketType::Standard, 500);
    Booking booking(1, "Вика", 1, { ticket });
    std::ostringstream out;
    out << booking;
    EXPECT_EQ(out.str(),
        "Бронирование 1\n"
        "Посетитель: Вика\n"
        "Сеанс: 1\n"
        "Статус: активно\n"
        "Билет 1, ряд 1, место 2, категория: обычный, стоимость: 500 р.\n"
        "Количество билетов: 1\n"
        "Общая стоимость: 500 р.\n");

    booking.cancel();
    std::ostringstream cancelledOut;
    cancelledOut << booking;
    EXPECT_NE(cancelledOut.str().find("Статус: отменено"), std::string::npos);
}