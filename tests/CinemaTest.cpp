#include <gtest/gtest.h>
#include <stdexcept>
#include "Cinema.hpp"

class CinemaTest : public ::testing::Test
{
protected:
    Cinema cinema;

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

TEST_F(CinemaTest, AddandSearchMovie)
{
    int id = cinema.addMovie("Начало", "Фантастика", 148, 12, "");
    EXPECT_EQ(cinema.getMovies().size(), 2);
    EXPECT_NE(id, movieId);
    EXPECT_EQ(cinema.findMovie(id).getTitle(), "Начало");
    EXPECT_EQ(cinema.findMovie(id).getDuration(), 148);
}

TEST_F(CinemaTest, UpdateMovie)
{
    cinema.updateMovie(movieId, "Новое название", "Комедия", 120, 16, "Описание");
    const Movie& movie = cinema.findMovie(movieId);
    EXPECT_EQ(movie.getTitle(), "Новое название");
    EXPECT_EQ(movie.getGenre(), "Комедия");
    EXPECT_EQ(movie.getDuration(), 120);
    EXPECT_EQ(movie.getAgeRating(), 16);
    EXPECT_EQ(movie.getDescription(), "Описание");

    int id = cinema.addMovie("Начало", "Фантастика", 148, 12, "");
    cinema.updateMovie(id, "Начало", "Фантастика", 150, 12, "");
    EXPECT_EQ(cinema.findMovie(id).getDuration(), 150);
}

TEST_F(CinemaTest, RemoveMovie)
{
    int id = cinema.addMovie("Начало", "Фантастика", 148, 12, "");
    cinema.removeMovie(id);
    EXPECT_EQ(cinema.getMovies().size(), 1);
    EXPECT_THROW(cinema.findMovie(id), std::out_of_range);
}

TEST_F(CinemaTest, ScheduledMovie)
{
    EXPECT_THROW(cinema.updateMovie(movieId, "Фильм", "Драма", 150, 12, ""), std::logic_error);
    EXPECT_THROW(cinema.removeMovie(movieId), std::logic_error);
    EXPECT_EQ(cinema.findMovie(movieId).getDuration(), 120);
}

TEST_F(CinemaTest, AddandSearchHall)
{
    int id = cinema.addHall("Зал 2", 4, 5, 1);
    EXPECT_EQ(cinema.getHalls().size(), 2);
    EXPECT_NE(id, hallId);
    EXPECT_EQ(cinema.findHall(id).getName(), "Зал 2");
    EXPECT_EQ(cinema.findHall(id).getCapacity(), 20);
}

TEST_F(CinemaTest, AddSession)
{
    int id = cinema.addSession(movieId, hallId, "2026-12-15", 1200);
    EXPECT_EQ(cinema.getSessions().size(), 2);
    EXPECT_NE(id, sessionId);
    const Session& day = cinema.findSession(sessionId);
    const Session& evening = cinema.findSession(id);
    EXPECT_EQ(evening.getMovieId(), movieId);
    EXPECT_EQ(evening.getHallId(), hallId);
    EXPECT_EQ(evening.getDuration(), 120);
    EXPECT_DOUBLE_EQ(day.getBasePrice(SeatType::Standard), 500);
    EXPECT_DOUBLE_EQ(evening.getBasePrice(SeatType::Standard), 600);
}

TEST_F(CinemaTest, InvalidSession)
{
    EXPECT_THROW(cinema.addSession(999, hallId, "2026-12-15", 720), std::out_of_range);
    EXPECT_THROW(cinema.addSession(movieId, 999, "2026-12-15", 720), std::out_of_range);
    EXPECT_THROW(cinema.addSession(movieId, hallId, "2026-12-15", 1440), std::invalid_argument);
}

TEST_F(CinemaTest, Overlap)
{
    EXPECT_THROW(cinema.addSession(movieId, hallId, "2026-12-15", 780), std::logic_error);
    int secondHall = cinema.addHall("Зал 2", 4, 5, 1);
    cinema.cancelSession(sessionId);
    EXPECT_NO_THROW(cinema.addSession(movieId, hallId, "2026-12-15", 720));
}

TEST_F(CinemaTest, SearchSessions)
{
    int secondMovie = cinema.addMovie("Начало", "Фантастика", 148, 12, "");
    cinema.addSession(movieId, hallId, "2026-12-16", 720);
    cinema.addSession(secondMovie, hallId, "2026-12-15", 1200);
    EXPECT_EQ(cinema.getSessions().size(), 3);
    EXPECT_EQ(cinema.getSessionsByMovie(movieId).size(), 2);
    EXPECT_EQ(cinema.getSessionsByMovie(secondMovie).size(), 1);
    EXPECT_TRUE(cinema.getSessionsByMovie(999).empty());
    EXPECT_EQ(cinema.getSessionsByDate("2026-12-15").size(), 2);
    EXPECT_EQ(cinema.getSessionsByDate("2026-12-16").size(), 1);
    EXPECT_TRUE(cinema.getSessionsByDate("2026-12-17").empty());
}

TEST_F(CinemaTest, CalculatePrice)
{
    int eveningId = cinema.addSession(movieId, hallId, "2026-12-15", 1200);
    EXPECT_DOUBLE_EQ(cinema.calculatePrice(sessionId, 1, 1, TicketType::Standard), 500);
    EXPECT_DOUBLE_EQ(cinema.calculatePrice(sessionId, 1, 1, TicketType::Student), 400);
    EXPECT_DOUBLE_EQ(cinema.calculatePrice(sessionId, 5, 1, TicketType::Child), 400);
    EXPECT_DOUBLE_EQ(cinema.calculatePrice(eveningId, 5, 1, TicketType::Standard), 960);
}

TEST_F(CinemaTest, SeatAvailability)
{
    EXPECT_TRUE(cinema.isSeatAvailable(sessionId, 1, 1));
    EXPECT_TRUE(cinema.getBookedSeats(sessionId).empty());
    cinema.createBooking("Вика", sessionId,{ {Seat(1, 1, SeatType::Standard), TicketType::Standard} });
    EXPECT_FALSE(cinema.isSeatAvailable(sessionId, 1, 1));
    EXPECT_TRUE(cinema.isSeatAvailable(sessionId, 1, 2));
    EXPECT_THROW(cinema.isSeatAvailable(sessionId, 6, 1), std::out_of_range);

    int secondId = cinema.addSession(movieId, hallId, "2026-12-16", 720);
    EXPECT_TRUE(cinema.isSeatAvailable(secondId, 1, 1));
    EXPECT_TRUE(cinema.getBookedSeats(secondId).empty());
}

TEST_F(CinemaTest, CreateBooking)
{
    int id = cinema.createBooking("Вика", sessionId,
        {
            {Seat(1, 1, SeatType::Standard), TicketType::Standard},
            {Seat(1, 2, SeatType::Standard), TicketType::Student},
            {Seat(5, 1, SeatType::VIP), TicketType::Child}
        });

    ASSERT_EQ(cinema.getBookings().size(), 1);

    const Booking& booking = cinema.findBooking(id);
    EXPECT_EQ(booking.getCustomerName(), "Вика");
    EXPECT_EQ(booking.getSessionId(), sessionId);
    EXPECT_EQ(booking.getTicketCount(), 3);
    EXPECT_DOUBLE_EQ(booking.getTotalPrice(), 1300);
    EXPECT_TRUE(booking.isActive());
    EXPECT_EQ(cinema.getBookedSeats(sessionId).size(), 3);
    ASSERT_EQ(booking.getTickets().size(), 3);

    int secondId = cinema.createBooking("Арина", sessionId, { {Seat(2, 1, SeatType::Standard), TicketType::Standard} });
    EXPECT_NE(id, secondId);
    EXPECT_EQ(cinema.getBookings().size(), 2);
}

TEST_F(CinemaTest, InvalidBooking)
{
    EXPECT_THROW(cinema.createBooking("Вика", sessionId, {}), std::invalid_argument);
    EXPECT_THROW(cinema.createBooking("", sessionId,{ {Seat(1, 1, SeatType::Standard), TicketType::Standard} }), std::invalid_argument);
    EXPECT_THROW(cinema.createBooking("Вика", sessionId, { {Seat(6, 1, SeatType::Standard), TicketType::Standard} }), std::out_of_range);
    EXPECT_TRUE(cinema.getBookings().empty());
}

TEST_F(CinemaTest, DuplicateSeat)
{
    cinema.createBooking("Вика", sessionId, { {Seat(1, 1, SeatType::Standard), TicketType::Standard} });
    EXPECT_THROW(cinema.createBooking("Арина", sessionId, { {Seat(1, 1, SeatType::Standard), TicketType::Student} }), std::logic_error);
    EXPECT_EQ(cinema.getBookings().size(), 1);
}

TEST_F(CinemaTest, CancelBooking)
{
    int id = cinema.createBooking("Вика", sessionId,{ {Seat(1, 1, SeatType::Standard), TicketType::Standard} });
    cinema.cancelBooking(id);
    EXPECT_FALSE(cinema.findBooking(id).isActive());

    EXPECT_TRUE(cinema.isSeatAvailable(sessionId, 1, 1));
    EXPECT_TRUE(cinema.getBookedSeats(sessionId).empty());
    EXPECT_THROW(cinema.cancelBooking(id), std::logic_error);
    EXPECT_NO_THROW(cinema.createBooking("Арина", sessionId, { {Seat(1, 1, SeatType::Standard), TicketType::Standard} }));
}

TEST_F(CinemaTest, CancelSession)
{
    int first = cinema.createBooking("Вика", sessionId,{ {Seat(1, 1, SeatType::Standard), TicketType::Standard} });
    int second = cinema.createBooking("Арина", sessionId, { {Seat(1, 2, SeatType::Standard), TicketType::Standard} });
    int otherSession = cinema.addSession(movieId, hallId, "2026-12-16", 720);
    int third = cinema.createBooking("Олег", otherSession, { {Seat(1, 1, SeatType::Standard), TicketType::Standard} });

    cinema.cancelSession(sessionId);
    EXPECT_TRUE(cinema.findSession(sessionId).isCancelled());
    EXPECT_FALSE(cinema.findBooking(first).isActive());
    EXPECT_FALSE(cinema.findBooking(second).isActive());
    EXPECT_TRUE(cinema.findBooking(third).isActive());
    EXPECT_TRUE(cinema.getBookedSeats(sessionId).empty());
    EXPECT_THROW(cinema.isSeatAvailable(sessionId, 1, 1), std::logic_error);
}

TEST_F(CinemaTest, NotFound)
{
    EXPECT_THROW(cinema.findMovie(999), std::out_of_range);
    EXPECT_THROW(cinema.findHall(999), std::out_of_range);
    EXPECT_THROW(cinema.findSession(999), std::out_of_range);
    EXPECT_THROW(cinema.findBooking(999), std::out_of_range);
    EXPECT_THROW(cinema.getBookedSeats(999), std::out_of_range);
}