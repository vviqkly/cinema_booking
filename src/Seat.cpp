/**
 * \file
 * \brief Реализация методов класса Seat.
 */

#include "Seat.hpp"
#include <stdexcept>

Seat::Seat(int row, int number, SeatType type) : row(row), number(number), type(type)
{
    if (row <= 0)
    {
        throw std::invalid_argument("Неверный номер ряда");
    }
    if (number <= 0)
    {
        throw std::invalid_argument("Неверный номер места");
    }
}

int Seat::getRow() const
{
    return row;
}

int Seat::getNumber() const
{
    return number;
}

SeatType Seat::getType() const
{
    return type;
}

bool Seat::operator==(const Seat& other) const
{
    return row == other.row && number == other.number;
}

std::ostream& operator<<(std::ostream& out, const Seat& seat)
{
    out << "Ряд: " << seat.row << ", место: " << seat.number
        << ", категория: " << (seat.type == SeatType::VIP ? "VIP" : "Standard");
    return out;
}