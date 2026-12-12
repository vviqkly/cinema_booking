/**
 * \file
 * \brief Работа с базой данных SQLite
 */

#include "Cinema.hpp"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QString>
#include <stdexcept>
#include <algorithm>

/**
 * \brief Выполнение SQL-запроса с параметрами
 * \param db подключение к БД
 * \param sql SQL-запрос
 * \param values значения параметров запроса
 * \return выполненный запрос
 */
static QSqlQuery execute(QSqlDatabase& db, const QString& sql, const QVariantList& values = {})
{
    QSqlQuery query(db);

    if (!query.prepare(sql))
    {
        throw std::runtime_error(query.lastError().text().toStdString());
    }

    for (const QVariant& value : values)
    {
        query.addBindValue(value);
    }

    if (!query.exec())
    {
        throw std::runtime_error(query.lastError().text().toStdString());
    }

    return query;
}

/**
 * \brief Создание таблиц БД, если они ещё не существуют
 * \details Таблицы: movies, halls, sessions, bookings, tickets
 */
static void createTables(QSqlDatabase& db)
{
    execute(db,
        "CREATE TABLE IF NOT EXISTS movies ("
        "id INTEGER PRIMARY KEY, "
        "title TEXT NOT NULL, "
        "genre TEXT NOT NULL, "
        "duration INTEGER NOT NULL, "
        "age_rating INTEGER NOT NULL, "
        "description TEXT)");

    execute(db,
        "CREATE TABLE IF NOT EXISTS halls ("
        "id INTEGER PRIMARY KEY, "
        "name TEXT NOT NULL, "
        "rows INTEGER NOT NULL, "
        "seats_per_row INTEGER NOT NULL, "
        "vip_rows INTEGER NOT NULL)");

    execute(db,
        "CREATE TABLE IF NOT EXISTS sessions ("
        "id INTEGER PRIMARY KEY, "
        "movie_id INTEGER NOT NULL REFERENCES movies(id), "
        "hall_id INTEGER NOT NULL REFERENCES halls(id), "
        "date TEXT NOT NULL, "
        "start_time INTEGER NOT NULL, "
        "duration INTEGER NOT NULL, "
        "standard_price REAL NOT NULL, "
        "vip_price REAL NOT NULL, "
        "cancelled INTEGER NOT NULL)");

    execute(db,
        "CREATE TABLE IF NOT EXISTS bookings ("
        "id INTEGER PRIMARY KEY, "
        "customer_name TEXT NOT NULL, "
        "session_id INTEGER NOT NULL REFERENCES sessions(id), "
        "status INTEGER NOT NULL)");

    execute(db,
        "CREATE TABLE IF NOT EXISTS tickets ("
        "id INTEGER PRIMARY KEY, "
        "booking_id INTEGER NOT NULL REFERENCES bookings(id), "
        "row_number INTEGER NOT NULL, "
        "seat_number INTEGER NOT NULL, "
        "seat_type INTEGER NOT NULL, "
        "ticket_type INTEGER NOT NULL, "
        "price REAL NOT NULL)");
}

QSqlDatabase openDatabase(const std::string& filename, const std::string& connectionName)
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", QString::fromStdString(connectionName));
    db.setDatabaseName(QString::fromStdString(filename));

    if (!db.open())
    {
        throw std::runtime_error(db.lastError().text().toStdString());
    }

    // включение проверки внешних ключей
    execute(db, "PRAGMA foreign_keys = ON");
    createTables(db);
    return db;
}

void saveDatabase(const Cinema& cinema, QSqlDatabase& db)
{
    if (!db.transaction())
    {
        throw std::runtime_error("Не удалось начать транзакцию");
    }

    try
    {
        // очистка таблиц в порядке, обратном их зависимостям
        execute(db, "DELETE FROM tickets");
        execute(db, "DELETE FROM bookings");
        execute(db, "DELETE FROM sessions");
        execute(db, "DELETE FROM halls");
        execute(db, "DELETE FROM movies");

        // запись данных в таблицы с учётом внешних ключей
        for (const Movie& movie : cinema.getMovies())
        {
            execute(db,
                "INSERT INTO movies VALUES (?, ?, ?, ?, ?, ?)",
                {
                    movie.getId(),
                    QString::fromStdString(movie.getTitle()),
                    QString::fromStdString(movie.getGenre()),
                    movie.getDuration(),
                    movie.getAgeRating(),
                    QString::fromStdString(movie.getDescription())
                });
        }

        for (const Hall& hall : cinema.getHalls())
        {
            execute(db,
                "INSERT INTO halls VALUES (?, ?, ?, ?, ?)",
                {
                    hall.getId(),
                    QString::fromStdString(hall.getName()),
                    hall.getRows(),
                    hall.getSeatsPerRow(),
                    hall.getVipRows()
                });
        }

        for (const Session* session : cinema.getSessions())
        {
            execute(db,
                "INSERT INTO sessions VALUES "
                "(?, ?, ?, ?, ?, ?, ?, ?, ?)",
                {
                    session->getId(),
                    session->getMovieId(),
                    session->getHallId(),
                    QString::fromStdString(session->getDate()),
                    session->getStartTime(),
                    session->getDuration(),
                    session->getStandardPrice(),
                    session->getVipPrice(),
                    session->isCancelled()
                });
        }

        for (const Booking& booking : cinema.getBookings())
        {
            execute(db,
                "INSERT INTO bookings VALUES (?, ?, ?, ?)",
                {
                    booking.getId(),
                    QString::fromStdString(booking.getCustomerName()),
                    booking.getSessionId(),
                    static_cast<int>(booking.getStatus())
                });

            for (const Ticket& ticket : booking.getTickets())
            {
                const Seat& seat = ticket.getSeat();

                execute(db,
                    "INSERT INTO tickets VALUES "
                    "(?, ?, ?, ?, ?, ?, ?)",
                    {
                        ticket.getId(),
                        booking.getId(),
                        seat.getRow(),
                        seat.getNumber(),
                        static_cast<int>(seat.getType()),
                        static_cast<int>(ticket.getType()),
                        ticket.getPrice()
                    });
            }
        }

        if (!db.commit())
        {
            throw std::runtime_error(db.lastError().text().toStdString());
        }
    }
    catch (...)
    {
        // откат транзакции при ошибке
        db.rollback();
        throw;
    }
}

void loadDatabase(Cinema& cinema, QSqlDatabase& db)
{
    // загрузка во временный объект, чтобы при ошибке не менять текущие данные
    Cinema loaded;

    QSqlQuery query = execute(db, "SELECT * FROM movies ORDER BY id");

    while (query.next())
    {
        int id = query.value(0).toInt();

        loaded.movies.emplace_back(id, query.value(1).toString().toStdString(),
            query.value(2).toString().toStdString(), query.value(3).toInt(),
            query.value(4).toInt(), query.value(5).toString().toStdString());

        // следующий ID должен быть больше всех загруженных ID
        loaded.nextMovieId = std::max(loaded.nextMovieId, id + 1);
    }

    query = execute(db, "SELECT * FROM halls ORDER BY id");

    while (query.next())
    {
        int id = query.value(0).toInt();

        loaded.halls.emplace_back(id, query.value(1).toString().toStdString(),
            query.value(2).toInt(), query.value(3).toInt(), query.value(4).toInt());

        loaded.nextHallId = std::max(loaded.nextHallId, id + 1);
    }

    query = execute(db, "SELECT * FROM sessions ORDER BY id");

    while (query.next())
    {
        int id = query.value(0).toInt();
        int movieId = query.value(1).toInt();
        int hallId = query.value(2).toInt();

        std::string date = query.value(3).toString().toStdString();

        int startTime = query.value(4).toInt();
        int duration = query.value(5).toInt();

        double standardPrice = query.value(6).toDouble();
        double vipPrice = query.value(7).toDouble();

        loaded.findMovie(movieId);
        loaded.findHall(hallId);

        std::unique_ptr<Session> session;

        if (Session::isEveningTime(startTime))
        {
            session = std::make_unique<EveningSession>(id, movieId, hallId, date, startTime, duration, standardPrice, vipPrice);
        }
        else
        {
            session = std::make_unique<DaySession>(id, movieId, hallId, date, startTime, duration, standardPrice, vipPrice);
        }

        if (query.value(8).toBool())
        {
            session->cancel();
        }

        loaded.sessions.push_back(std::move(session));

        loaded.nextSessionId = std::max(loaded.nextSessionId, id + 1);
    }

    query = execute(db, "SELECT * FROM bookings ORDER BY id");

    while (query.next())
    {
        int id = query.value(0).toInt();

        std::string customerName = query.value(1).toString().toStdString();

        int sessionId = query.value(2).toInt();

        BookingStatus status = static_cast<BookingStatus>(query.value(3).toInt());

        const Session& session = loaded.findSession(sessionId);
        const Hall& hall = loaded.findHall(session.getHallId());

        std::vector<Ticket> tickets;

        QSqlQuery ticketQuery = execute(db,
            "SELECT id, row_number, seat_number, "
            "seat_type, ticket_type, price "
            "FROM tickets WHERE booking_id = ? ORDER BY id",
            { id });

        while (ticketQuery.next())
        {
            int ticketId = ticketQuery.value(0).toInt();
            int row = ticketQuery.value(1).toInt();
            int number = ticketQuery.value(2).toInt();

            const Seat& seat = hall.getSeat(row, number);

            SeatType seatType = static_cast<SeatType>(ticketQuery.value(3).toInt());

            if (seat.getType() != seatType)
            {
                throw std::runtime_error("Неверная категория места в БД");
            }

            TicketType ticketType = static_cast<TicketType>(ticketQuery.value(4).toInt());

            double price = ticketQuery.value(5).toDouble();

            tickets.emplace_back(ticketId, sessionId, seat, ticketType, price);

            loaded.nextTicketId = std::max(loaded.nextTicketId, ticketId + 1);
        }

        loaded.bookings.emplace_back(id, customerName, sessionId, tickets, status);

        loaded.nextBookingId = std::max(loaded.nextBookingId, id + 1);
    }

    // замена текущих данных после успешной загрузки
    cinema = std::move(loaded);
}