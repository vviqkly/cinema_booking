/**
 * \file
 * \brief Класс для создания бронирования
 */
#pragma once
#include "Cinema.hpp"

/**
 * \brief Пошаговое создание бронирования (паттерн строитель)
 * \details Поля: ссылка на кинотеатр, имя посетителя, ID сеанса, вектор выбранных мест с типами билетов
 */
class BookingBuilder
{
private:
    Cinema& cinema;
    std::string customerName;
    int sessionId = 0;
    std::vector<SeatSelection> selections;
public:
    /**
     * \brief Конструктор, инициализирует ссылку на кинотеатр
     */
    BookingBuilder(Cinema& cinema);

    /**
     * \brief Установка имени посетителя (проверка на непустое)
     */
    void setCustomerName(const std::string& name);
    /**
     * \brief Выбор сеанса с проверкой его существования и статуса
     * \details При смене сеанса выбранные места сбрасываются
     */
    void setSession(int id);

    /**
     * \brief Добавление места к бронированию
     * \details Проверяется выбран ли сеанс, существует ли место, свободно ли оно, не выбрано ли дважды и корректен ли тип билета
     */
    void addSeat(int row, int number, TicketType type);
    /**
     * \brief Удаление места из выбранных
     * \throw std::logic_error если место не выбрано
     */
    void removeSeat(int row, int number);

    /**
     * \brief Подсчёт стоимости выбранных мест до подтверждения бронирования
     */
    double getTotalPrice() const;

    /**
     * \brief Создание бронирования и сброс выбранных данных
     * \return ID созданного бронирования
     * \throw std::logic_error если сеанс не выбран или место уже занято
     */
    int build();

    void reset(); ///< сброс имени, ID сеанса и выбранных мест
};