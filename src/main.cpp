/**
 * \file
 * \brief Консольный интерфейс кинотеатра
 */

#include "Cinema.hpp"
#include "BookingBuilder.hpp"
#include <QCoreApplication>
#include <QSqlDatabase>
#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <filesystem>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

/**
 * \brief Чтение целого числа с проверкой ввода
 */
int readInt()
{
    int value;

    if (!(std::cin >> value))
    {
        throw std::invalid_argument("Введите число");
    }

    return value;
}

/**
 * \brief Вывод схемы зала для выбранного сеанса
 * \details S - обычное место, V - VIP, X - занятое место
 */
void printSeats(const Cinema& cinema, int sessionId)
{
    const Session& session = cinema.findSession(sessionId);
    const Hall& hall = cinema.findHall(session.getHallId());

    if (session.isCancelled())
    {
        throw std::logic_error("Сеанс отменен");
    }

    std::cout << "\n" << hall.getName() << "\n";
    std::cout << "         ЭКРАН\n\n";

    for (int r = 1; r <= hall.getRows(); ++r)
    {
        std::cout << "Ряд " << r << ": ";

        for (int n = 1; n <= hall.getSeatsPerRow(); ++n)
        {
            if (!cinema.isSeatAvailable(sessionId, r, n))
            {
                std::cout << "X ";
            }
            else if (hall.getSeat(r, n).getType() == SeatType::VIP)
            {
                std::cout << "V ";
            }
            else
            {
                std::cout << "S ";
            }
        }

        std::cout << "\n";
    }

    std::cout << "\nS - обычное, V - VIP, X - занято\n";
}

/**
 * \brief Запуск консольной версии
 * \details Загрузка данных, вывод меню, обработка команд и сохранение изменений в БД
 * \return 0 при успешном завершении, 1 при ошибке
 */
int main(int argc, char* argv[])
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    QCoreApplication app(argc, argv);

    try
    {
        //if (!std::filesystem::exists("cinema.db"))
        //{
        //    throw std::runtime_error("Файл cinema.db не найден");
        //}

        Cinema cinema;
        QSqlDatabase db = openDatabase("cinema.db", "main");
        loadDatabase(cinema, db);

        // основной цикл меню
        while (true)
        {
            std::cout << "\n      КИНОТЕАТР      \n"
                << "1. Фильмы\n"
                << "2. Расписание сеансов\n"
                << "3. Схема зала\n"
                << "4. Забронировать места\n"
                << "5. Все бронирования\n"
                << "6. Отменить бронирование\n"
                << "0. Выход\n"
                << "\nВыберите действие: ";

            bool changed = false;

            try
            {
                int choice = readInt();

                if (choice == 0)
                {
                    break;
                }

                switch (choice)
                {
                case 1:
                    for (const Movie& movie : cinema.getMovies())
                    {
                        std::cout << movie << "\n\n";
                    }
                    break;

                case 2:
                    for (const Session* session : cinema.getSessions())
                    {
                        if (session->isCancelled())
                        {
                            continue;
                        }

                        std::cout << session->getId() << " | "
                            << session->getDate() << " | "
                            << std::setfill('0')
                            << std::setw(2)
                            << session->getStartTime() / 60
                            << ":"
                            << std::setw(2)
                            << session->getStartTime() % 60
                            << std::setfill(' ')
                            << " | "
                            << cinema.findMovie(session->getMovieId()).getTitle()
                            << " | "
                            << cinema.findHall(session->getHallId()).getName()
                            << " | S: "
                            << session->getBasePrice(SeatType::Standard)
                            << " | V: "
                            << session->getBasePrice(SeatType::VIP)
                            << "\n";
                    }
                    break;

                case 3:
                {
                    std::cout << "ID сеанса: ";
                    int sessionId = readInt();

                    printSeats(cinema, sessionId);
                    break;
                }

                case 4:
                {
                    // пошаговый выбор билетов для бронирования
                    BookingBuilder builder(cinema);

                    std::cout << "ID сеанса: ";
                    int sessionId = readInt();

                    builder.setSession(sessionId);

                    printSeats(cinema, sessionId);

                    std::string name;

                    std::cout << "Имя посетителя: ";
                    std::getline(std::cin >> std::ws, name);

                    builder.setCustomerName(name);

                    std::cout << "Количество билетов: ";
                    int count = readInt();

                    if (count <= 0)
                    {
                        throw std::invalid_argument("Неверное количество билетов");
                    }

                    for (int i = 0; i < count; ++i)
                    {
                        std::cout << "\nБилет " << i + 1 << "\n";

                        std::cout << "Ряд и место: ";
                        int row = readInt();
                        int number = readInt();

                        std::cout << "1 - обычный, 2 - студенческий, " << "3 - детский: ";

                        int type = readInt();

                        if (type < 1 || type > 3)
                        {
                            throw std::invalid_argument("Неверная категория");
                        }

                        builder.addSeat(row, number, static_cast<TicketType>(type - 1));
                    }

                    std::cout << "Итого: " << builder.getTotalPrice() << " р.\n";
                    std::cout << "Подтвердить? (1 - да, 0 - нет): ";

                    if (readInt() == 1)
                    {
                        int id = builder.build();
                        changed = true;
                        std::cout << cinema.findBooking(id) << "\n";
                    }
                    break;
                }

                case 5:
                    if (cinema.getBookings().empty())
                    {
                        std::cout << "Бронирований нет\n";
                    }

                    for (const Booking& booking : cinema.getBookings())
                    {
                        std::cout << booking << "\n";
                    }
                    break;

                case 6:
                {
                    std::cout << "ID бронирования: ";
                    int id = readInt();

                    cinema.cancelBooking(id);
                    changed = true;

                    std::cout << "Бронирование отменено\n";
                    break;
                }

                default:
                    std::cout << "Неверная команда\n";
                }
            }
            catch (const std::exception& e)
            {
                if (std::cin.eof())
                {
                    break;
                }

                if (std::cin.fail())
                {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }

                std::cout << "Ошибка: " << e.what() << "\n";
            }

            // сохранение только после изменения данных
            if (changed)
            {
                saveDatabase(cinema, db);
                std::cout << "Изменения сохранены\n";
            }
        }

        db.close();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}