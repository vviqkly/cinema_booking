#pragma once
#include <iostream>
#include <string>

class Movie
{
private:
    int id;
    std::string title;
    std::string genre;
    int duration;
    int ageRating;
    std::string description;
public:
    Movie(int id, const std::string& title, const std::string& genre,
        int duration, int ageRating, const std::string& description);

    int getId() const;
    const std::string& getTitle() const;
    const std::string& getGenre() const;
    int getDuration() const;
    int getAgeRating() const;
    const std::string& getDescription() const;

    void setTitle(const std::string& title);
    void setGenre(const std::string& genre);
    void setDuration(int duration);
    void setAgeRating(int ageRating);
    void setDescription(const std::string& description);

    friend std::ostream& operator<<(std::ostream& out, const Movie& movie);
};