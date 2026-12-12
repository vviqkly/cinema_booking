#include <gtest/gtest.h>
#include <stdexcept>
#include "Session.hpp"

TEST(SessionTest, Constructor)
{
    DaySession session(1, 2, 3, "2026-12-15", 720, 120);
    EXPECT_EQ(session.getId(), 1);
    EXPECT_EQ(session.getMovieId(), 2);
    EXPECT_EQ(session.getHallId(), 3);
    EXPECT_EQ(session.getDate(), "2026-12-15");
    EXPECT_EQ(session.getStartTime(), 720);
    EXPECT_EQ(session.getDuration(), 120);
    EXPECT_DOUBLE_EQ(session.getStandardPrice(), 500);
    EXPECT_DOUBLE_EQ(session.getVipPrice(), 800);
}

TEST(SessionTest, InvalidId)
{
    EXPECT_THROW(DaySession(0, 1, 1, "2026-12-15", 720, 120), std::invalid_argument);
    EXPECT_THROW(DaySession(1, 0, 1, "2026-12-15", 720, 120), std::invalid_argument);
    EXPECT_THROW(DaySession(1, 1, 0, "2026-12-15", 720, 120), std::invalid_argument);
}

TEST(SessionTest, InvalidDate)
{
    EXPECT_THROW(DaySession(1, 1, 1, "15.12.2026", 720, 120), std::invalid_argument);
    EXPECT_THROW(DaySession(1, 1, 1, "202a-12-15", 720, 120), std::invalid_argument);
    EXPECT_THROW(DaySession(1, 1, 1, "1999-12-15", 720, 120), std::invalid_argument);
    EXPECT_THROW(DaySession(1, 1, 1, "2026-02-30", 720, 120), std::invalid_argument);
}

TEST(SessionTest, LeapYear)
{
    EXPECT_NO_THROW(DaySession(1, 1, 1, "2028-02-29", 720, 120));
    EXPECT_THROW(DaySession(1, 1, 1, "2026-02-29", 720, 120), std::invalid_argument);
}

TEST(SessionTest, InvalidTime)
{
    EXPECT_THROW(DaySession(1, 1, 1, "2026-12-15", -1, 120), std::invalid_argument);
    EXPECT_THROW(DaySession(1, 1, 1, "2026-12-15", 720, 0), std::invalid_argument);
}

TEST(SessionTest, InvalidPrice)
{
    EXPECT_THROW(DaySession(1, 1, 1, "2026-12-15", 720, 120, 0, 800), std::invalid_argument);
    EXPECT_THROW(DaySession(1, 1, 1, "2026-12-15", 720, 120, 500, -1), std::invalid_argument);
}

TEST(SessionTest, DayPrice)
{
    DaySession session(1, 1, 1, "2026-12-15", 720, 120);
    EXPECT_DOUBLE_EQ(session.getBasePrice(SeatType::Standard), 500);
    EXPECT_DOUBLE_EQ(session.getBasePrice(SeatType::VIP), 800);
}

TEST(SessionTest, EveningPrice)
{
    EveningSession session(1, 1, 1, "2026-12-15", 1200, 120);
    EXPECT_DOUBLE_EQ(session.getBasePrice(SeatType::Standard), 600);
    EXPECT_DOUBLE_EQ(session.getBasePrice(SeatType::VIP), 960);
}

TEST(SessionTest, InvalidSeatType)
{
    DaySession session(1, 1, 1, "2026-12-15", 720, 120);
    EXPECT_THROW(session.getBasePrice(static_cast<SeatType>(2)), std::invalid_argument);
}

TEST(SessionTest, EveningTime)
{
    EXPECT_TRUE(Session::isEveningTime(0));
    EXPECT_TRUE(Session::isEveningTime(5 * 60 + 59));
    EXPECT_FALSE(Session::isEveningTime(6 * 60));
    EXPECT_FALSE(Session::isEveningTime(17 * 60 + 59));
    EXPECT_TRUE(Session::isEveningTime(18 * 60));
    EXPECT_THROW(Session::isEveningTime(-1), std::invalid_argument);
}

TEST(SessionTest, EndTime)
{
    DaySession session(1, 1, 1, "2026-12-15", 720, 120);
    EXPECT_EQ(session.getEndTime(), 840);
    EXPECT_EQ(session.getEndDayOffset(), 0);
}

TEST(SessionTest, Midnight)
{
    EveningSession session(1, 1, 1, "2026-12-15", 23 * 60, 120);
    EXPECT_EQ(session.getEndTime(), 60);
    EXPECT_EQ(session.getEndDayOffset(), 1);
}

TEST(SessionTest, Overlap)
{
    DaySession a(1, 1, 1, "2026-12-15", 720, 120);
    DaySession b(2, 1, 1, "2026-12-15", 780, 120);
    DaySession c(3, 1, 1, "2026-12-15", 840, 120);
    EXPECT_TRUE(a.overlapsWith(b));
    EXPECT_FALSE(a.overlapsWith(c));
}

TEST(SessionTest, MidnightOverlap)
{
    EveningSession a(1, 1, 1, "2026-12-15", 23 * 60, 180);
    EveningSession b(2, 1, 1, "2026-12-16", 60, 120);
    EveningSession c(3, 1, 1, "2026-12-16", 120, 120);
    EXPECT_TRUE(a.overlapsWith(b));
    EXPECT_FALSE(a.overlapsWith(c));
}

TEST(SessionTest, Cancel)
{
    DaySession session(1, 1, 1, "2026-12-15", 720, 120);
    EXPECT_FALSE(session.isCancelled());
    session.cancel();
    EXPECT_TRUE(session.isCancelled());
}