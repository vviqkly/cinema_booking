/**
 * \file
 * \brief Реализация методов класса Booking
 */

#include "Booking.hpp"
#include <stdexcept>

Booking::Booking(int id, const std::string& customerName, int sessionId, const std::vector<Ticket>& tickets, BookingStatus status) : 
    id(id), customerName(customerName), sessionId(sessionId), tickets(tickets), status(status) {

    if (id <= 0 || sessionId <= 0)
    {
        throw std::invalid_argument("Неверный ID");
    }

    if (customerName.empty())
    {
        throw std::invalid_argument("Имя посетителя не может быть пустым");
    }

    if (tickets.empty())
    {
        throw std::invalid_argument("В бронировании должен быть хотя бы 1 билет");
    }

    if (status != BookingStatus::Active && status != BookingStatus::Cancelled)
    {
        throw std::invalid_argument("Неверный статус бронирования");
    }

    for (std::size_t i = 0; i < tickets.size(); ++i)
    {
        if (tickets[i].getSessionId() != sessionId)
        {
            throw std::invalid_argument("Можно забронировать билеты только но один сеанс");
        }

        for (std::size_t j = i + 1; j < tickets.size(); ++j)
        {
            if (tickets[i].getSeat() == tickets[j].getSeat())
            {
                throw std::invalid_argument("Место забронировано дважды");
            }

            if (tickets[i].getId() == tickets[j].getId())
            {
                throw std::invalid_argument("ID билета повторяется");
            }
        }
    }
}

int Booking::getId() const
{
    return id;
}

const std::string& Booking::getCustomerName() const
{
    return customerName;
}

int Booking::getSessionId() const
{
    return sessionId;
}

const std::vector<Ticket>& Booking::getTickets() const
{
    return tickets;
}

BookingStatus Booking::getStatus() const
{
    return status;
}

int Booking::getTicketCount() const
{
    return static_cast<int>(tickets.size());
}

double Booking::getTotalPrice() const
{
    double total = 0;

    for (const Ticket& ticket : tickets)
    {
        total += ticket.getPrice();
    }

    return total;
}

bool Booking::isActive() const
{
    return status == BookingStatus::Active;
}

void Booking::cancel()
{
    if (!isActive())
    {
        throw std::logic_error("Бронирование уже отменено");
    }

    status = BookingStatus::Cancelled;
}

std::ostream& operator<<(std::ostream& out, const Booking& booking)
{
    out << "Бронирование " << booking.id << "\n";
    out << "Посетитель: " << booking.customerName << "\n";
    out << "Сеанс: " << booking.sessionId << "\n";

    out << "Статус: " << (booking.isActive() ? "активно" : "отменено") << "\n";

    for (const Ticket& ticket : booking.tickets)
    {
        out << ticket << "\n";
    }

    out << "Количество билетов: " << booking.getTicketCount() << "\n";
    out << "Общая стоимость: " << booking.getTotalPrice() << " р.\n";

    return out;
}