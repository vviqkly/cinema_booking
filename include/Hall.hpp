/**
 * \file
 * \brief Класс зала кинотеатра
 */
#pragma once
#include "Seat.hpp"
#include <string>
#include <vector>

 /**
  * \brief Кинозал
  * \details Поля: ID, название, количество рядов, количество мест в ряду, количество VIP-рядов, вектор мест
  */
class Hall
{
private:
    int id;
    std::string name;
    int rows;
    int seatsPerRow;
    int vipRows;

    std::vector<Seat> seats;

    /**
     * \brief Создание мест в зале
     * \details Последние vipRows рядов отводятся под VIP-места, остальные - обычные места
     */
    void generateSeats();
public:
    /**
     * \brief Конструктор с проверкой на корректность ввода
     */
    Hall(int id, const std::string& name, int rows, int seatsPerRow, int vipRows);

    /**
     * \brief Геттеры для всех полей
     */
    int getId() const;  ///< ID
    const std::string& getName() const; ///< название
    int getRows() const; ///< кол-во рядов
    int getSeatsPerRow() const; ///< кол-во мест в ряду
    int getVipRows() const; ///< кол-во вип рядов
    int getCapacity() const; ///< общее кол-во мест в зале
    const std::vector<Seat>& getSeats() const; ///< вектор мест

    /**
     * \brief Проверка существования места в зале
     * \return true, если место существует, иначе false
     */
    bool hasSeat(int row, int number) const;

    /**
     * \brief Получение места по номеру ряда и места
     * \return ссылка на место (const)
     * \throw std::out_of_range если места не существует
     */
    const Seat& getSeat(int row, int number) const;
};