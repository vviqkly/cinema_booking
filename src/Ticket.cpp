/**
 * \file
 * \brief Реализация методов класса Ticket
 */

#include "Ticket.hpp"
#include <stdexcept>
#include <cmath>

Ticket::Ticket(int id, int sessionId, const Seat& seat, TicketType type, double price) : 
    id(id), sessionId(sessionId), seat(seat), type(type), price(price) {
    if (id <= 0 || sessionId <= 0)
    {
        throw std::invalid_argument("Ytdthysq ID");
    }

    if (price <= 0)
    {
        throw std::invalid_argument("Неверная стоимость билета");
    }

    if (type != TicketType::Standard && type != TicketType::Student && type != TicketType::Child)
    {
        throw std::invalid_argument("Неверный тип билета");
    }
}

int Ticket::getId() const
{
    return id;
}

int Ticket::getSessionId() const
{
    return sessionId;
}

const Seat& Ticket::getSeat() const
{
    return seat;
}

TicketType Ticket::getType() const
{
    return type;
}

double Ticket::getPrice() const
{
    return price;
}

double Ticket::calculatePrice(double basePrice, TicketType type)
{
    if (basePrice <= 0)
    {
        throw std::invalid_argument("Неверная стоимость");
    }

    double price;
    switch (type)
    {
    case TicketType::Standard:
        price = basePrice;
        break;

    case TicketType::Student:
        price = basePrice * 0.8;
        break;

    case TicketType::Child:
        price = basePrice * 0.5;
        break;

    default:
        throw std::invalid_argument("Неверный тип билета");
    }

    return std::round(price * 100) / 100;
}

std::ostream& operator<<(std::ostream& out, const Ticket& ticket)
{
    out << "Билет " << ticket.id << ", ряд " << ticket.seat.getRow() << ", место " << ticket.seat.getNumber() << ", категория: ";

    switch (ticket.type)
    {
    case TicketType::Standard:
        out << "обычный";
        break;

    case TicketType::Student:
        out << "студенческий";
        break;

    case TicketType::Child:
        out << "детский";
        break;
    }

    out << ", стоимость: " << ticket.price << " р.";

    return out;
}