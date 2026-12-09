#pragma once
#include "Cinema.hpp"

class BookingBuilder
{
private:
    Cinema& cinema;
    std::string customerName;
    int sessionId = 0;
    std::vector<SeatSelection> selections;
public:
    BookingBuilder(Cinema& cinema);

    void setCustomerName(const std::string& name);
    void setSession(int id);

    void addSeat(int row, int number, TicketType type);
    void removeSeat(int row, int number);

    double getTotalPrice() const;

    int build();
    void reset();
};