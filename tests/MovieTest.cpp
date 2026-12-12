#include <gtest/gtest.h>
#include <stdexcept>
#include <sstream>
#include "Movie.hpp"

TEST(MovieTest, Constructor)
{
    Movie movie(1, "Интерстеллар", "Фантастика", 169, 12, "Описание");
    EXPECT_EQ(movie.getId(), 1);
    EXPECT_EQ(movie.getTitle(), "Интерстеллар");
    EXPECT_EQ(movie.getGenre(), "Фантастика");
    EXPECT_EQ(movie.getDuration(), 169);
    EXPECT_EQ(movie.getAgeRating(), 12);
    EXPECT_EQ(movie.getDescription(), "Описание");
}

TEST(MovieTest, InvalidId)
{
    EXPECT_THROW(Movie(0, "Фильм", "Драма", 120, 12, ""), std::invalid_argument);
    EXPECT_THROW(Movie(-1, "Фильм", "Драма", 120, 12, ""), std::invalid_argument);
}

TEST(MovieTest, Setters)
{
    Movie movie(1, "Интерстеллар", "Фантастика", 169, 12, "Описание");

    movie.setTitle("Начало");
    movie.setGenre("Триллер");
    movie.setDuration(148);
    movie.setAgeRating(16);
    movie.setDescription("Новое описание");

    EXPECT_EQ(movie.getTitle(), "Начало");
    EXPECT_EQ(movie.getGenre(), "Триллер");
    EXPECT_EQ(movie.getDuration(), 148);
    EXPECT_EQ(movie.getAgeRating(), 16);
    EXPECT_EQ(movie.getDescription(), "Новое описание");
}

TEST(MovieTest, InvalidTitle)
{
    Movie movie(1, "Фильм", "Драма", 120, 12, "");
    EXPECT_THROW(movie.setTitle(""), std::invalid_argument);
}

TEST(MovieTest, InvalidGenre)
{
    Movie movie(1, "Фильм", "Драма", 120, 12, "");
    EXPECT_THROW(movie.setGenre(""), std::invalid_argument);
}

TEST(MovieTest, InvalidDuration)
{
    Movie movie(1, "Фильм", "Драма", 120, 12, "");
    EXPECT_THROW(movie.setDuration(0), std::invalid_argument);
    EXPECT_THROW(movie.setDuration(-10), std::invalid_argument);
}

TEST(MovieTest, InvalidAgeRating)
{
    Movie movie(1, "Фильм", "Драма", 120, 12, "");
    EXPECT_THROW(movie.setAgeRating(-1), std::invalid_argument);
}

TEST(MovieTest, Output)
{
    Movie movie(1, "Фильм", "Драма", 120, 12, "Описание");

    std::ostringstream out;
    out << movie;

    EXPECT_EQ(out.str(),
        "ID: 1\n"
        "Название: Фильм\n"
        "Жанр: Драма\n"
        "Продолжительность: 120 мин.\n"
        "Возрастное ограничение: 12+\n"
        "Описание: Описание");
}