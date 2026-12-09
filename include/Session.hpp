#pragma once
#include "Seat.hpp"
#include <string>

class Session
{
private:
    int id;
    int movieId;
    int hallId;
    std::string date;
    int startTime;
    int duration;
    double standardPrice;
    double vipPrice;

    bool cancelled = false;

    static int dateToDays(const std::string& date);
protected:
    double getPriceWithoutMultiplier(SeatType type) const;

public:
    Session(int id, int movieId, int hallId, const std::string& date, int startTime, 
        int duration, double standardPrice = 500.0, double vipPrice = 800.0);
    virtual ~Session() = default;

    int getId() const;
    int getMovieId() const;
    int getHallId() const;
    const std::string& getDate() const;
    int getStartTime() const;
    int getEndTime() const;
    int getEndDayOffset() const;
    int getDuration() const;

    double getStandardPrice() const;
    double getVipPrice() const;

    virtual double getBasePrice(SeatType type) const = 0;

    bool overlapsWith(const Session& other) const;

    static bool isEveningTime(int startTime);

    bool isCancelled() const;
    void cancel();
};

class DaySession : public Session
{
public:
    using Session::Session;
    double getBasePrice(SeatType type) const override;
};

class EveningSession : public Session
{
private:
    static const double eveningMultiplier;
public:
    using Session::Session;
    double getBasePrice(SeatType type) const override;
};