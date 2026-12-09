/**
 * \file
 * \brief Реализация методов класса Hall
 */

#include "Hall.hpp"
#include <stdexcept>
#include <limits>

Hall::Hall(int id, const std::string& name, int rows, int seatsPerRow, int vipRows)
    : id(id), name(name), rows(rows), seatsPerRow(seatsPerRow), vipRows(vipRows) {
    if (id <= 0 || name.empty())
    {
        throw std::invalid_argument("Неверные данные зала");
    }

    if (rows <= 0 || seatsPerRow <= 0)
    {
        throw std::invalid_argument("Неверные размеры зала");
    }

    if (vipRows < 0 || vipRows > rows)
    {
        throw std::invalid_argument("Неверное количество VIP-рядов");
    }

    if (rows > std::numeric_limits<int>::max() / seatsPerRow)
    {
        throw std::invalid_argument("Слишком большая вместимость зала");
    }

    generateSeats();
}

void Hall::generateSeats()
{
    for (int i = 0; i < rows; ++i)
    {
        SeatType type = SeatType::Standard;

        if (i >= rows - vipRows) type = SeatType::VIP;

        for (int j = 0; j < seatsPerRow; ++j)
        {
            seats.emplace_back(i + 1, j + 1, type);
        }
    }
}

int Hall::getId() const
{
    return id;
}

const std::string& Hall::getName() const
{
    return name;
}

int Hall::getRows() const
{
    return rows;
}

int Hall::getSeatsPerRow() const
{
    return seatsPerRow;
}

int Hall::getVipRows() const
{
    return vipRows;
}

int Hall::getCapacity() const
{
    return rows * seatsPerRow;
}

const std::vector<Seat>& Hall::getSeats() const
{
    return seats;
}

bool Hall::hasSeat(int row, int number) const
{
    return row > 0 && row <= rows && number > 0 && number <= seatsPerRow;
}

const Seat& Hall::getSeat(int row, int number) const
{
    if (!hasSeat(row, number))
    {
        throw std::out_of_range("Такого места не существует");
    }

    int index = (row - 1) * seatsPerRow + (number - 1);

    return seats[index];
}