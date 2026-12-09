#pragma once
#include "Movie.hpp"
#include "Hall.hpp"
#include "Session.hpp"
#include "Booking.hpp"
#include <vector>
#include <memory>
#include <utility>
#include <cstddef>

using SeatSelection = std::pair<Seat, TicketType>;

class QSqlDatabase;

class Cinema
{
private:
    std::vector<Movie> movies;
    std::vector<Hall> halls;
    std::vector<std::unique_ptr<Session>> sessions;
    std::vector<Booking> bookings;

    int nextMovieId = 1;
    int nextHallId = 1;
    int nextSessionId = 1;
    int nextBookingId = 1;
    int nextTicketId = 1;

    template<typename T>
    static std::size_t findIndexById(const std::vector<T>& objects, int id);

    friend void loadDatabase(Cinema& cinema, QSqlDatabase& db);
public:
    int addMovie(const std::string& title, const std::string& genre, int duration, int ageRating, const std::string& description);
    void updateMovie(int id, const std::string& title, const std::string& genre, int duration, int ageRating, const std::string& description);
    void removeMovie(int id);
    const Movie& findMovie(int id) const;
    const std::vector<Movie>& getMovies() const;

    int addHall(const std::string& name, int rows, int seatsPerRow, int vipRows);
    const Hall& findHall(int id) const;
    const std::vector<Hall>& getHalls() const;

    int addSession(int movieId, int hallId, const std::string& date, int startTime, double standardPrice = 500.0, double vipPrice = 800.0);
    void cancelSession(int id);
    const Session& findSession(int id) const;
    std::vector<const Session*> getSessions() const;
    std::vector<const Session*> getSessionsByMovie(int movieId) const;
    std::vector<const Session*> getSessionsByDate(const std::string& date) const;

    bool isSeatAvailable(int sessionId, int row, int number) const;
    std::vector<Seat> getBookedSeats(int sessionId) const;
    int createBooking(const std::string& customerName, int sessionId, const std::vector<SeatSelection>& selections);
    void cancelBooking(int id);
    const Booking& findBooking(int id) const;
    const std::vector<Booking>& getBookings() const;

    double calculatePrice(int sessionId, int row, int number, TicketType type) const;
};

//
QSqlDatabase openDatabase(const std::string& filename, const std::string& connectionName);
void saveDatabase(const Cinema& cinema, QSqlDatabase& db);
void loadDatabase(Cinema& cinema, QSqlDatabase& db);