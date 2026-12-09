/**
 * \file
 * \brief Класс сиденья (места) в зале
 */
#pragma once
#include <iostream>

/**
 * \brief Тип места
 */
enum class SeatType
{
    Standard, ///< Обычное место, базовая цена
    VIP ///< Вип место, повышенная цена
};

/**
* Место в зале
 * \details Поля: номер ряда, номер места в ряду, тип места
 */
class Seat
{
private:
    int row;
    int number;
    SeatType type;
public:
    /**
     * \brief Конструктор с проверкой на корректность ввода
     */
    Seat(int row, int number, SeatType type);

    /**
     * \brief Геттеры для каждого поля
     */
    int getRow() const;
    int getNumber() const;
    SeatType getType() const;

    /**
     * \brief Оператор сравнения мест
     * \return true, если номера рядов и мест совпадают, иначе false.
     */
    bool operator==(const Seat& other) const;

    /**
     * \brief Вывод информации о месте (все поля класса)
     */
    friend std::ostream& operator<<(std::ostream& out,const Seat& seat);
};