/**
 * \file
 * \brief Реализация методов класса BookingBuilder
 */

#include "BookingBuilder.hpp"
#include <stdexcept>

BookingBuilder::BookingBuilder(Cinema& cinema) : cinema(cinema) {
}

void BookingBuilder::setCustomerName(const std::string& name)
{
    if (name.empty())
    {
        throw std::invalid_argument("Имя посетителя не может быть пустым");
    }
    customerName = name;
}

void BookingBuilder::setSession(int id)
{
    const Session& session = cinema.findSession(id);

    if (session.isCancelled())
    {
        throw std::logic_error("Сеанс отменен");
    }

    if (sessionId != id)
    {
        selections.clear();
    }

    sessionId = id;
}

void BookingBuilder::addSeat(int row, int number, TicketType type)
{
    if (sessionId == 0)
    {
        throw std::logic_error("Сеанс не выбран");
    }

    const Session& session = cinema.findSession(sessionId);
    const Hall& hall = cinema.findHall(session.getHallId());
    const Seat& seat = hall.getSeat(row, number);

    for (const SeatSelection& selection : selections)
    {
        if (selection.first == seat)
        {
            throw std::logic_error("Место выбрано дважды");
        }
    }

    if (!cinema.isSeatAvailable(sessionId, row, number))
    {
        throw std::logic_error("Место уже занято");
    }

    cinema.calculatePrice(sessionId, row, number, type);

    selections.emplace_back(seat, type);
}

void BookingBuilder::removeSeat(int row, int number)
{
    for (std::size_t i = 0; i < selections.size(); ++i)
    {
        if (selections[i].first.getRow() == row && selections[i].first.getNumber() == number)
        {
            selections.erase(selections.begin() + i);
            return;
        }
    }

    throw std::logic_error("Место не выбрано");
}

double BookingBuilder::getTotalPrice() const
{
    double total = 0;

    for (const SeatSelection& selection : selections)
    {
        total += cinema.calculatePrice(sessionId, selection.first.getRow(),
            selection.first.getNumber(), selection.second);
    }

    return total;
}

int BookingBuilder::build()
{
    if (sessionId == 0)
    {
        throw std::logic_error("Сеанс не выбран");
    }

    int bookingId = cinema.createBooking(customerName, sessionId, selections);
    reset();
    return bookingId;
}

void BookingBuilder::reset()
{
    customerName.clear();
    sessionId = 0;
    selections.clear();
}