#pragma once
#include "Seat.hpp"
#include <string>
#include <vector>

class Hall
{
private:
    int id;
    std::string name;
    int rows;
    int seatsPerRow;
    int vipRows;

    std::vector<Seat> seats;

    void generateSeats();
public:
    Hall(int id, const std::string& name, int rows,
        int seatsPerRow, int vipRows);

    int getId() const;
    const std::string& getName() const;
    int getRows() const;
    int getSeatsPerRow() const;
    int getVipRows() const;
    int getCapacity() const;

    const std::vector<Seat>& getSeats() const;

    bool hasSeat(int row, int number) const;
    const Seat& getSeat(int row, int number) const;
};