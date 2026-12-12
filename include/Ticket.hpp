/**
 * \file
 * \brief Класс билета
 */
#pragma once
#include "Seat.hpp"
#include <iostream>

/**
 * \brief Тип билета
 */
enum class TicketType
{
    Standard, ///< обычный билет, без скидки
    Student, ///< студенческий билет, скидка 20%
    Child ///< детский билет, скидка 50%
};

/**
 * \brief Билет
 * \details Поля: ID билета, ID сеанса, место, тип билета, стоимость
 */
class Ticket
{
private:
    int id;
    int sessionId;
    Seat seat;
    TicketType type;
    double price;
public:
    /**
     * \brief Конструктор с проверкой на корректность ввода
     */
    Ticket(int id, int sessionId, const Seat& seat, TicketType type, double price);

    /**
     * \brief Геттеры для полей
     */
    int getId() const; ///< ID билета
    int getSessionId() const; ///< ID сеанса
    const Seat& getSeat() const; ///< место
    TicketType getType() const; ///< тип билета
    double getPrice() const; ///< стоимость

    /**
     * \brief Расчёт стоимости билета с учётом скидки
     * \param basePrice цена места с учётом тарифа сеанса
     * \param type тип билета
     * \return стоимость билета (с округлением до копеек)
     * \throw std::invalid_argument при неверной цене или типе билета
     */
    static double calculatePrice(double basePrice, TicketType type);

    /**
     * \brief Вывод информации о билете (ID, ряд, место, категория, стоимость)
     */
    friend std::ostream& operator<<(std::ostream& out, const Ticket& ticket);
};