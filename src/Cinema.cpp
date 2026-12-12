/**
 * \file
 * \brief Реализация методов класса Cinema
 */

#include "Cinema.hpp"
#include <stdexcept>

// 
template<typename T>
std::size_t Cinema::findIndexById(const std::vector<T>& objects, int id)
{
    for (std::size_t i = 0; i < objects.size(); ++i)
    {
        if (objects[i].getId() == id) return i;
    }

    throw std::out_of_range("Объект не найден");
}

int Cinema::addMovie(const std::string& title, const std::string& genre, int duration, int ageRating, const std::string& description)
{
    movies.emplace_back(nextMovieId, title, genre, duration, ageRating, description);
    return nextMovieId++;
}

void Cinema::updateMovie(int id, const std::string& title, const std::string& genre, int duration, int ageRating, const std::string& description)
{
    std::size_t index = findIndexById(movies, id);
    if (duration != movies[index].getDuration())
    {
        for (const std::unique_ptr<Session>& session : sessions)
        {
            if (session->getMovieId() == id)
            {
                throw std::logic_error("Нельзя поменять продолжительность фильма, который уже есть в расписании");
            }
        }
    }
    movies[index] = Movie(id, title, genre, duration, ageRating, description);
}

void Cinema::removeMovie(int id)
{
    std::size_t index = findIndexById(movies, id);

    for (const std::unique_ptr<Session>& session : sessions)
    {
        if (session->getMovieId() == id)
        {
            throw std::logic_error("Нельзя удалить фильм, который уже есть в расписании");
        }
    }
    movies.erase(movies.begin() + index);
}

const Movie& Cinema::findMovie(int id) const
{
    return movies[findIndexById(movies, id)];
}

const std::vector<Movie>& Cinema::getMovies() const
{
    return movies;
}

//
int Cinema::addHall(const std::string& name, int rows, int seatsPerRow, int vipRows)
{
    halls.emplace_back(nextHallId, name, rows, seatsPerRow, vipRows);
    return nextHallId++;
}

const Hall& Cinema::findHall(int id) const
{
    return halls[findIndexById(halls, id)];
}

const std::vector<Hall>& Cinema::getHalls() const
{
    return halls;
}

//
int Cinema::addSession(int movieId, int hallId, const std::string& date, int startTime, double standardPrice, double vipPrice)
{
    const Movie& movie = findMovie(movieId);
    findHall(hallId);
    std::unique_ptr<Session> session;

    if (Session::isEveningTime(startTime))
    {
        session = std::make_unique<EveningSession>(nextSessionId, movieId, hallId, 
            date, startTime, movie.getDuration(), standardPrice, vipPrice);
    }
    else
    {
        session = std::make_unique<DaySession>(nextSessionId, movieId, hallId, 
            date, startTime, movie.getDuration(), standardPrice, vipPrice);
    }

    for (const std::unique_ptr<Session>& existing : sessions)
    {
        if (!existing->isCancelled() && session->overlapsWith(*existing))
        {
            throw std::logic_error("Сеансы пересекаются");
        }
    }

    sessions.push_back(std::move(session));
    return nextSessionId++;
}

void Cinema::cancelSession(int id)
{
    for (const std::unique_ptr<Session>& session : sessions)
    {
        if (session->getId() == id)
        {
            for (Booking& booking : bookings)
            {
                if (booking.getSessionId() == id && booking.isActive())
                {
                    booking.cancel();
                }
            }
            session->cancel();
            return;
        }
    }

    throw std::out_of_range("Сеанс не найден");
}

const Session& Cinema::findSession(int id) const
{
    for (const std::unique_ptr<Session>& session : sessions)
    {
        if (session->getId() == id)
        {
            return *session;
        }
    }

    throw std::out_of_range("Сеанс не найден");
}

std::vector<const Session*> Cinema::getSessions() const
{
    std::vector<const Session*> result;

    for (const std::unique_ptr<Session>& session : sessions)
    {
        result.push_back(session.get());
    }

    return result;
}

std::vector<const Session*> Cinema::getSessionsByMovie(int movieId) const
{
    std::vector<const Session*> result;

    for (const std::unique_ptr<Session>& session : sessions)
    {
        if (session->getMovieId() == movieId)
        {
            result.push_back(session.get());
        }
    }

    return result;
}

std::vector<const Session*> Cinema::getSessionsByDate(const std::string& date) const
{
    std::vector<const Session*> result;

    for (const std::unique_ptr<Session>& session : sessions)
    {
        if (session->getDate() == date)
        {
            result.push_back(session.get());
        }
    }

    return result;
}

//
bool Cinema::isSeatAvailable(int sessionId, int row, int number) const
{
    const Session& session = findSession(sessionId);
    if (session.isCancelled())
    {
        throw std::logic_error("Сеанс отменен");
    }

    const Hall& hall = findHall(session.getHallId());
    const Seat& seat = hall.getSeat(row, number);

    for (const Booking& booking : bookings)
    {
        if (booking.getSessionId() == sessionId && booking.isActive())
        {
            for (const Ticket& ticket : booking.getTickets())
            {
                if (ticket.getSeat() == seat) return false;
            }
        }
    }

    return true;
}

std::vector<Seat> Cinema::getBookedSeats(int sessionId) const
{
    findSession(sessionId);

    std::vector<Seat> result;

    for (const Booking& booking : bookings)
    {
        if (booking.getSessionId() == sessionId &&
            booking.isActive())
        {
            for (const Ticket& ticket : booking.getTickets())
            {
                result.push_back(ticket.getSeat());
            }
        }
    }

    return result;
}

//
double Cinema::calculatePrice(int sessionId, int row, int number, TicketType type) const
{
    const Session& session = findSession(sessionId);
    const Hall& hall = findHall(session.getHallId());
    const Seat& seat = hall.getSeat(row, number);

    double basePrice = session.getBasePrice(seat.getType());
    return Ticket::calculatePrice(basePrice, type);
}

//
int Cinema::createBooking(const std::string& customerName, int sessionId, const std::vector<SeatSelection>& selections)
{
    const Session& session = findSession(sessionId);
    const Hall& hall = findHall(session.getHallId());

    if (selections.empty())
    {
        throw std::invalid_argument("Для бронирования нужно выбрать место");
    }

    std::vector<Ticket> tickets;

    int ticketId = nextTicketId;

    for (const SeatSelection& selection : selections)
    {
        int row = selection.first.getRow();
        int number = selection.first.getNumber();
        TicketType type = selection.second;
        const Seat& seat = hall.getSeat(row, number);

        if (!isSeatAvailable(sessionId, row, number))
        {
            throw std::logic_error("Место уже занято");
        }

        double price = calculatePrice(sessionId, row, number, type);
        tickets.emplace_back(ticketId, sessionId, seat, type, price);
        ++ticketId;
    }

    bookings.emplace_back(nextBookingId, customerName,sessionId, tickets);
    nextTicketId = ticketId;
    return nextBookingId++;
}

void Cinema::cancelBooking(int id)
{
    std::size_t index = findIndexById(bookings, id);
    bookings[index].cancel();
}

const Booking& Cinema::findBooking(int id) const
{
    return bookings[findIndexById(bookings, id)];
}

const std::vector<Booking>& Cinema::getBookings() const
{
    return bookings;
}