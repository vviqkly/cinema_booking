/**
 * \file
 * \brief Класс кинотеатра и функции для работы с БД
 */
#pragma once
#include "Movie.hpp"
#include "Hall.hpp"
#include "Session.hpp"
#include "Booking.hpp"
#include <vector>
#include <memory>
#include <utility>
#include <cstddef>

using SeatSelection = std::pair<Seat, TicketType>; ///< выбранное место и тип билета

class QSqlDatabase;

/**
 * \brief Кинотеатр
 * \details Поля: векторы фильмов, залов, сеансов и бронирований, счётчики ID для создания новых объектов
 */
class Cinema
{
private:
    std::vector<Movie> movies;
    std::vector<Hall> halls;
    std::vector<std::unique_ptr<Session>> sessions; ///< вектор указателей на сеансы (дневные и вечерние)
    std::vector<Booking> bookings;

    /**
     * \brief Счётчики для выдачи ID новым объектам
     */
    int nextMovieId = 1;
    int nextHallId = 1;
    int nextSessionId = 1;
    int nextBookingId = 1;
    int nextTicketId = 1;

    /**
     * \brief Шаблонная функция поиска индекса объекта в векторе по ID
     * 
     */
    template<typename T>
    static std::size_t findIndexById(const std::vector<T>& objects, int id);

    friend void loadDatabase(Cinema& cinema, QSqlDatabase& db); ///< загрузка данных с доступом к закрытым полям класса
public:
    /**
     * \brief Добавление фильма
     * \return ID нового фильма
     */
    int addMovie(const std::string& title, const std::string& genre, int duration, int ageRating, const std::string& description);
    /**
     * \brief Изменение информации о фильме
     * \throw std::logic_error если меняется продолжительность фильма, который уже есть в расписании
     */
    void updateMovie(int id, const std::string& title, const std::string& genre, int duration, int ageRating, const std::string& description);
    /**
     * \brief Удаление фильма
     * \throw std::logic_error если фильм уже есть в расписании
     */
    void removeMovie(int id);
    /**
     * \brief Поиск фильма по ID
     * \throw std::out_of_range если фильм не найден
     */
    const Movie& findMovie(int id) const;
    const std::vector<Movie>& getMovies() const; ///< вектор фильмов

    /**
     * \brief Добавление зала
     * \return ID нового зала
     */
    int addHall(const std::string& name, int rows, int seatsPerRow, int vipRows);
    /**
     * \brief Поиск зала по ID
     * \throw std::out_of_range если зал не найден
     */
    const Hall& findHall(int id) const;
    const std::vector<Hall>& getHalls() const; ///< вектор залов

    /**
     * \brief Добавление сеанса
     * \details В зависимости от времени создаётся DaySession или EveningSession, продолжительность берётся из фильма, проверяется пересечение с другими неотменёнными сеансами
     * \return ID нового сеанса
     * \throw std::logic_error если сеансы пересекаются
     */
    int addSession(int movieId, int hallId, const std::string& date, int startTime, double standardPrice = 500.0, double vipPrice = 800.0);
    /**
     * \brief Отмена сеанса и всех активных бронирований на него
     * \throw std::out_of_range если сеанс не найден
     */
    void cancelSession(int id);
    /**
     * \brief Поиск сеанса по ID
     * \throw std::out_of_range если сеанс не найден
     */
    const Session& findSession(int id) const;
    std::vector<const Session*> getSessions() const; ///< вектор указателей на все сеансы
    std::vector<const Session*> getSessionsByMovie(int movieId) const; ///< сеансы по ID фильма
    std::vector<const Session*> getSessionsByDate(const std::string& date) const; ///< сеансы по дате

    /**
     * \brief Проверка доступности места на сеанс
     * \return true, если место не занято активным бронированием, иначе false
     * \throw std::logic_error если сеанс отменён
     * \throw std::out_of_range если сеанс, зал или место не найдены
     */
    bool isSeatAvailable(int sessionId, int row, int number) const;
    /**
     * \brief Получение занятых мест на сеанс (только активные бронирования)
     */
    std::vector<Seat> getBookedSeats(int sessionId) const;
    /**
     * \brief Создание бронирования
     * \details Проверяется доступность мест, рассчитывается стоимость, создаются билеты и само бронирование
     * \return ID нового бронирования
     */
    int createBooking(const std::string& customerName, int sessionId, const std::vector<SeatSelection>& selections);
    /**
     * \brief Отмена бронирования по ID
     * \throw std::out_of_range если бронирование не найдено
     * \throw std::logic_error если бронирование уже отменено
     */
    void cancelBooking(int id);
    /**
     * \brief Поиск бронирования по ID
     * \throw std::out_of_range если бронирование не найдено
     */
    const Booking& findBooking(int id) const;
    const std::vector<Booking>& getBookings() const; ///< вектор бронирований

    /**
     * \brief Расчёт стоимости билета
     * \details Учитываются тип места, тариф сеанса (виртуальный метод getBasePrice) и скидка по типу билета
     * \return итоговая стоимость билета
     */
    double calculatePrice(int sessionId, int row, int number, TicketType type) const;
};

//
/**
 * \brief Открытие БД и создание таблиц при их отсутствии
 * \param filename имя файла БД
 * \param connectionName имя подключения
 * \return подключение к БД
 * \throw std::runtime_error при ошибке работы с БД
 */
QSqlDatabase openDatabase(const std::string& filename, const std::string& connectionName);
/**
 * \brief Сохранение данных кинотеатра в БД
 * \details Таблицы перезаписываются в одной транзакции, при ошибке изменения отменяются
 */
void saveDatabase(const Cinema& cinema, QSqlDatabase& db);
/**
 * \brief Загрузка данных из БД
 * \details Восстанавливаются объекты кинотеатра и счётчики ID
 */
void loadDatabase(Cinema& cinema, QSqlDatabase& db);