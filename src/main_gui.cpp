/**
 * \file
 * \brief Запуск графического интерфейса кинотеатра
 */

#include "Cinema.hpp"
#include <QApplication>
#include <QSqlDatabase>
#include <QMessageBox>
#include <filesystem>
#include <stdexcept>

int runGui(Cinema& cinema, QSqlDatabase& db);

/**
 * \brief Запуск графической версии
 * \details Проверка наличия БД, загрузка данных и запуск интерфейса
 * \return код завершения приложения
 */
int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    try
    {
        if (!std::filesystem::exists("cinema.db"))
        {
            throw std::runtime_error("Файл cinema.db не найден");
        }

        Cinema cinema;

        QSqlDatabase db = openDatabase("cinema.db", "main");

        loadDatabase(cinema, db);

        int result = runGui(cinema, db);

        db.close();

        return result;
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(nullptr, "Ошибка", QString::fromUtf8(e.what()));
        return 1;
    }
}