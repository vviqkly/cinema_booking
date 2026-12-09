/**
 * \file
 * \brief Классы сеансов (дневной, вечерний/ночной)
 */
#pragma once
#include "Seat.hpp"
#include <string>

 /**
  * \brief Абстрактный класс сеанса
  * \details Поля: ID сеанса, фильма и зала, дата, время начала, продолжительность, цены обычных и VIP-мест, статус (отменен или нет)
  */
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

    /**
     * \brief Перевод даты в количество дней с 01.01.2000 с проверкой на корректность даты
     * \param date дата в формате YYYY-MM-DD
     * \return кол-во дней
     */
    static int dateToDays(const std::string& date);
protected:
    /**
     * \brief Получение стоимости места без учёта времени сеанса (с проверкой типа места)
     */
    double getPriceWithoutMultiplier(SeatType type) const;

public:
    /**
     * \brief Конструктор с проверкой на корректность ввода
     */
    Session(int id, int movieId, int hallId, const std::string& date, int startTime, 
        int duration, double standardPrice = 500.0, double vipPrice = 800.0);
    virtual ~Session() = default; ///< виртуальный деструктор

    /**
     * \brief Геттеры для полей
     */
    int getId() const;  ///< ID сеанса
    int getMovieId() const; ///< ID фильма
    int getHallId() const; ///< ID зала
    const std::string& getDate() const; ///< дата
    int getStartTime() const; ///< время начала (в минутах)
    int getEndTime() const; ///< время конца (в минутах)
    int getEndDayOffset() const; ///< смещение дня окончания относительно дня начала (для вечерних/ночных)
    int getDuration() const; ///< продолжительность

    double getStandardPrice() const; ///< базовая цена билета
    double getVipPrice() const; ///< цена билета на вип место

    /**
     * \brief Виртуальная функция функция расчёта стоимости места
     * \details реализация в DaySession и EveningSession
     * \return цена на определенное время
     */
    virtual double getBasePrice(SeatType type) const = 0;

    /**
     * \brief Проверка пересечения сеансов
     * \details учитываются зал, дата, время и смена даты
     * \return true, если сеансы пересекаются в одном зале, иначе false
     */
    bool overlapsWith(const Session& other) const;

    /**
     * \brief Проверка необходимости повышенного тарифа
     * \return true, если время с 18:00 до 06:00, иначе false
     */
    static bool isEveningTime(int startTime);


    bool isCancelled() const; ///< проверка отменен сеанс или нет
    void cancel(); ///< отмена
};

/**
 * \brief Дневной сеанс
 * \details без наценки
 */
class DaySession : public Session
{
public:
    using Session::Session;
    double getBasePrice(SeatType type) const override;
};

/**
 * \brief Вечерний (ночной) сеанс
 * \details наценка по сравнению с дневным
 */
class EveningSession : public Session
{
private:
    static const double eveningMultiplier; ///< на сколько повышается цена
public:
    using Session::Session;
    double getBasePrice(SeatType type) const override;
};