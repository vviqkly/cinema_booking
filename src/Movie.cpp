/**
 * \file
 * \brief Реализация методов класса Movie
 */

#include "Movie.hpp"
#include <stdexcept>

Movie::Movie(int id, const std::string& title, const std::string& genre,
    int duration, int ageRating, const std::string& description) : id(id) {
    if (id <= 0)
    {
        throw std::invalid_argument("Неверный ID фильма");
    }

    setTitle(title);
    setGenre(genre);
    setDuration(duration);
    setAgeRating(ageRating);
    setDescription(description);
}

int Movie::getId() const
{
    return id;
}

const std::string& Movie::getTitle() const
{
    return title;
}

const std::string& Movie::getGenre() const
{
    return genre;
}

int Movie::getDuration() const
{
    return duration;
}

int Movie::getAgeRating() const
{
    return ageRating;
}

const std::string& Movie::getDescription() const
{
    return description;
}

void Movie::setTitle(const std::string& title)
{
    if (title.empty())
    {
        throw std::invalid_argument("Название фильма не может быть пустым");
    }

    this->title = title;
}

void Movie::setGenre(const std::string& genre)
{
    if (genre.empty())
    {
        throw std::invalid_argument("Жанр не может быть пустым");
    }

    this->genre = genre;
}

void Movie::setDuration(int duration)
{
    if (duration <= 0)
    {
        throw std::invalid_argument("Неверная продолжительность фильма");
    }
    this->duration = duration;
}

void Movie::setAgeRating(int ageRating)
{
    if (ageRating < 0)
    {
        throw std::invalid_argument("Неверное возрастное ограничение");
    }
    this->ageRating = ageRating;
}

void Movie::setDescription(const std::string& description)
{
    this->description = description;
}

std::ostream& operator<<(std::ostream& out, const Movie& movie)
{
    out << "ID: " << movie.id << "\n" << "Название: " << movie.title << "\n" << "Жанр: " << movie.genre << "\n"
        << "Продолжительность: " << movie.duration << " мин.\n" << "Возрастное ограничение: " << movie.ageRating << "+\n"
        << "Описание: " << movie.description;
    return out;
}