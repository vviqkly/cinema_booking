#pragma once
#include "Ticket.hpp"
#include <string>
#include <vector>
#include <iostream>

enum class BookingStatus
{
    Active,
    Cancelled
};

class Booking
{
private:
    int id;
    std::string customerName;
    int sessionId;
    std::vector<Ticket> tickets;
    BookingStatus status;
public:
    Booking(int id, const std::string& customerName, int sessionId,
        const std::vector<Ticket>& tickets, BookingStatus status = BookingStatus::Active);

    int getId() const;
    const std::string& getCustomerName() const;
    int getSessionId() const;
    const std::vector<Ticket>& getTickets() const;
    BookingStatus getStatus() const;

    int getTicketCount() const;
    double getTotalPrice() const;

    bool isActive() const;
    void cancel();

    friend std::ostream& operator<<(std::ostream& out, const Booking& booking);
};