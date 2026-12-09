/**
 * \file
 * \brief Реализация методов класса Session, DaySession и EveningSession
 */
#include "Session.hpp"
#include <stdexcept>
#include <cmath>
 
const double EveningSession::eveningMultiplier = 1.2; ///< наценка на вечерние сеансы

Session::Session(int id, int movieId, int hallId, const std::string& date,
    int startTime, int duration, double standardPrice, double vipPrice) : 
    id(id), movieId(movieId), hallId(hallId), date(date), startTime(startTime), 
    duration(duration), standardPrice(standardPrice), vipPrice(vipPrice) {
    if (id <= 0 || movieId <= 0 || hallId <= 0)
    {
        throw std::invalid_argument("Неверный ID");
    }

    dateToDays(date);

    if (startTime < 0 || startTime >= 1440)
    {
        throw std::invalid_argument("Неверное время начала");
    }

    if (duration <= 0)
    {
        throw std::invalid_argument("Неверная продолжительность");
    }

    if (standardPrice <= 0 || vipPrice <= 0)
    {
        throw std::invalid_argument("Неверная стоимость");
    }
}

int Session::getId() const
{
    return id;
}

int Session::getMovieId() const
{
    return movieId;
}

int Session::getHallId() const
{
    return hallId;
}

const std::string& Session::getDate() const
{
    return date;
}

int Session::getStartTime() const
{
    return startTime;
}

int Session::getEndTime() const
{
    return (startTime + duration) % 1440;
}

int Session::getEndDayOffset() const
{
    return (startTime + duration) / 1440;
}

int Session::getDuration() const
{
    return duration;
}

double Session::getStandardPrice() const
{
    return standardPrice;
}

double Session::getVipPrice() const
{
    return vipPrice;
}

double Session::getPriceWithoutMultiplier(SeatType type) const
{
    if (type == SeatType::Standard) return standardPrice;
    if (type == SeatType::VIP) return vipPrice;

    throw std::invalid_argument("Неверная категория места");
}

bool Session::isEveningTime(int startTime)
{
    if (startTime < 0 || startTime >= 1440)
    {
        throw std::invalid_argument("Неверное время");
    }
    return startTime >= 18 * 60 || startTime < 6 * 60;
}

int Session::dateToDays(const std::string& date)
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
    {
        throw std::invalid_argument("Неверный формат даты");
    }

    for (int i = 0; i < 10; ++i)
    {
        if (i != 4 && i != 7)
        {
            if (date[i] < '0' || date[i] > '9')
            {
                throw std::invalid_argument("Неверная дата");
            }
        }
    }

    int year = std::stoi(date.substr(0, 4));
    int month = std::stoi(date.substr(5, 2));
    int day = std::stoi(date.substr(8, 2));

    if (year < 2000 || year > 2100 || month < 1 || month > 12)
    {
        throw std::invalid_argument("Неверная дата");
    }

    int monthDays[12] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    if (year % 4 == 0)
    {
        monthDays[1] = 29;
    }

    if (day < 1 || day > monthDays[month - 1])
    {
        throw std::invalid_argument("Неверный день");
    }

    int days = 0;

    for (int y = 2000; y < year; ++y)
    {
        days += 365;
        if (y % 4 == 0) ++days;
    }

    for (int i = 0; i < month - 1; ++i)
    {
        days += monthDays[i];
    }

    return days + day - 1;
}

bool Session::overlapsWith(const Session& other) const
{
    if (hallId != other.hallId)
    {
        return false;
    }

    int firstStart = dateToDays(date) * 1440 + startTime;
    int secondStart = dateToDays(other.date) * 1440 + other.startTime;
    int firstEnd = firstStart + duration;
    int secondEnd = secondStart + other.duration;

    return firstStart < secondEnd && secondStart < firstEnd;
}
bool Session::isCancelled() const
{
    return cancelled;
}

void Session::cancel()
{
    cancelled = true;
}

// DaySession
double DaySession::getBasePrice(SeatType type) const ///< цена для дневного сеанса
{
    return getPriceWithoutMultiplier(type);
}

// EveningSession
double EveningSession::getBasePrice(SeatType type) const ///< цена для вечернего сеанса
{
    return getPriceWithoutMultiplier(type) * eveningMultiplier;
}