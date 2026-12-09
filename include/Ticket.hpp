#pragma once
#include "Seat.hpp"
#include <iostream>

enum class TicketType
{
    Standard,
    Student,
    Child
};

class Ticket
{
private:
    int id;
    int sessionId;
    Seat seat;
    TicketType type;
    double price;
public:
    Ticket(int id, int sessionId, const Seat& seat, TicketType type, double price);

    int getId() const;
    int getSessionId() const;
    const Seat& getSeat() const;
    TicketType getType() const;
    double getPrice() const;

    static double calculatePrice(double basePrice, TicketType type);

    friend std::ostream& operator<<(std::ostream& out, const Ticket& ticket);
};