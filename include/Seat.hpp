#pragma once
#include <iostream>

enum class SeatType
{
    Standard,
    VIP
};

class Seat
{
private:
    int row;
    int number;
    SeatType type;
public:
    Seat(int row, int number, SeatType type);

    int getRow() const;
    int getNumber() const;
    SeatType getType() const;

    bool operator==(const Seat& other) const;

    friend std::ostream& operator<<(std::ostream& out,const Seat& seat);
};