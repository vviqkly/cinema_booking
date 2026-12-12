/**
 * \file
 * \brief Класс бронирования
 */
#pragma once
#include "Ticket.hpp"
#include <string>
#include <vector>
#include <iostream>

/**
 * \brief Статус бронирования
 */
enum class BookingStatus
{
    Active, ///< активно
    Cancelled ///< отменено
};

/**
 * \brief Бронирование
 * \details Поля: ID, имя посетителя, ID сеанса, вектор билетов, статус
 */
class Booking
{
private:
    int id;
    std::string customerName;
    int sessionId;
    std::vector<Ticket> tickets;
    BookingStatus status;
public:
    /**
     * \brief Конструктор с проверкой на корректность ввода
     * \details В бронировании должен быть хотя бы один билет, все билеты на один сеанс, без повторяющихся мест и ID билетов
     */
    Booking(int id, const std::string& customerName, int sessionId, const std::vector<Ticket>& tickets, BookingStatus status = BookingStatus::Active);

    /**
     * \brief Геттеры для полей
     */
    int getId() const; ///< ID бронирования
    const std::string& getCustomerName() const; ///< имя посетителя
    int getSessionId() const; ///< ID сеанса
    const std::vector<Ticket>& getTickets() const; ///< вектор билетов
    BookingStatus getStatus() const; ///< статус

    int getTicketCount() const; ///< кол-во билетов

    double getTotalPrice() const; ///< Подсчёт общей стоимости бронирования

    bool isActive() const; ///< проверка активно ли бронирование
    /**
     * \brief Отмена бронирования (изменение статуса)
     * \throw std::logic_error если бронирование уже отменено
     */
    void cancel();

    /**
     * \brief Вывод информации о бронировании (в том числе билеты и общая стоимость)
     */
    friend std::ostream& operator<<(std::ostream& out, const Booking& booking);
};