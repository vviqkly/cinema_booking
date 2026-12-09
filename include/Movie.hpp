/**
 * \file
 * \brief Класс фильма
 */
#pragma once
#include <iostream>
#include <string>

 /**
  * \brief Фильм
  * \details Поля: ID, название, жанр, продолжительность, возрастное ограничение, описание
  */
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
    /**
     * \brief Конструктор с проверкой на корректность ввода
     */
    Movie(int id, const std::string& title, const std::string& genre,
        int duration, int ageRating, const std::string& description);

    /**
     * \brief Геттеры для всех полей
     */
    int getId() const;  ///< ID
    const std::string& getTitle() const; ///< название
    const std::string& getGenre() const; ///< жанр
    int getDuration() const; ///< продолжительность
    int getAgeRating() const; ///< возраст
    const std::string& getDescription() const; ///< описание

    /**
     * \brief Сеттеры для полей с проверками на корректность ввода
     */
    void setTitle(const std::string& title); ///< изменение названия (проверка на непустое)
    void setGenre(const std::string& genre); ///< изменение жанра (проверка на непустой)
    void setDuration(int duration); ///< изменение продолжительности (проверка на положительное число)
    void setAgeRating(int ageRating); ///< изменение возрастного ограничения (проверка на положительное число)
    void setDescription(const std::string& description); ///< изменение описания

    /**
     * \brief Вывод информации о фильме (все поля класса)
     */
    friend std::ostream& operator<<(std::ostream& out, const Movie& movie);
};