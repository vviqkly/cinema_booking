/**
 * \file
 * \brief Графический интерфейс кинотеатра (Qt)
 */

#include "Cinema.hpp"
#include "BookingBuilder.hpp"
#include <QtWidgets>
#include <QSqlDatabase>
#include <QSignalBlocker>
#include <algorithm>
#include <set>
#include <sstream>
#include <stdexcept>
#include <limits>

/**
 * \brief Перевод времени из минут в формат HH:mm
 */
static QString timeText(int minutes)
{
    return QTime(0, 0).addSecs(minutes * 60).toString("HH:mm");
}

/**
 * \brief Форматирование цены (два знака после запятой)
 */
static QString money(double price)
{
    return QString::number(price, 'f', 2) + " р.";
}

/**
 * \brief Проверка наличия свободных мест на сеанс
 * \return true, если сеанс не отменён и есть свободные места, иначе false
 */
static bool hasFreeSeats(const Cinema& cinema, const Session& session)
{
    if (session.isCancelled())
        return false;

    const Hall& hall = cinema.findHall(session.getHallId());

    return cinema.getBookedSeats(session.getId()).size()
        < static_cast<std::size_t>(hall.getCapacity());
}

/**
 * \brief Формирование строки с информацией о сеансе
 */
static QString sessionText(const Cinema& cinema, const Session& session)
{
    return QString("%1 | %2 | %3 | %4 | %5")
        .arg(session.getId())
        .arg(QString::fromStdString(
            cinema.findMovie(session.getMovieId()).getTitle()))
        .arg(QString::fromStdString(session.getDate()))
        .arg(timeText(session.getStartTime()))
        .arg(QString::fromStdString(
            cinema.findHall(session.getHallId()).getName()));
}

/**
 * \brief Отображение места в таблице зала
 * \details Цвет зависит от типа места и его доступности
 */
static void showSeat(QTableWidgetItem* item, const Seat& seat, bool available)
{
    item->setTextAlignment(Qt::AlignCenter);
    item->setForeground(QBrush(QColor("#794660")));
    item->setText(QString::number(seat.getNumber()));
    item->setData(Qt::UserRole, false);

    if (!available)
    {
        item->setBackground(QBrush(QColor("#c6c0c5")));
        item->setText("X");
    }
    else if (seat.getType() == SeatType::VIP)
    {
        item->setBackground(QBrush(QColor("#cbb7e5")));
    }
    else
    {
        item->setBackground(QBrush(QColor("#f0c9db")));
    }
}

/**
 * \brief Добавление кнопок подтверждения и отмены в диалоговое окно
 * \return true, если данные подтверждены, иначе false
 */
static bool confirmForm(QDialog& dialog, QFormLayout& form)
{
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);

    form.addRow(&buttons);

    QObject::connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);

    QObject::connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    return dialog.exec() == QDialog::Accepted;
}

/**
 * \brief Окно добавления или изменения фильма
 * \param id 0 для добавления фильма, иначе ID фильма для изменения
 * \return true, если данные были изменены, иначе false
 */
static bool movieDialog(QWidget* parent, Cinema& cinema, int id)
{
    QDialog dialog(parent);
    dialog.setWindowTitle("Фильм");

    QFormLayout form(&dialog);

    QLineEdit title;
    QLineEdit genre;
    QSpinBox duration;
    QComboBox age;
    QTextEdit description;

    duration.setRange(1, 1440);
    duration.setValue(90);

    age.addItems({ "0", "6", "12", "16", "18" });

    if (id != 0)
    {
        const Movie& movie = cinema.findMovie(id);

        title.setText(QString::fromStdString(movie.getTitle()));
        genre.setText(QString::fromStdString(movie.getGenre()));
        duration.setValue(movie.getDuration());
        age.setCurrentText(QString::number(movie.getAgeRating()));
        description.setPlainText(QString::fromStdString(movie.getDescription()));
    }

    form.addRow("Название:", &title);
    form.addRow("Жанр:", &genre);
    form.addRow("Продолжительность:", &duration);
    form.addRow("Возрастное ограничение:", &age);
    form.addRow("Описание:", &description);

    if (!confirmForm(dialog, form)) return false;

    if (id == 0)
    {
        cinema.addMovie(title.text().trimmed().toStdString(), genre.text().trimmed().toStdString(),
            duration.value(), age.currentText().toInt(), description.toPlainText().toStdString());
    }
    else
    {
        cinema.updateMovie(id, title.text().trimmed().toStdString(), genre.text().trimmed().toStdString(),
            duration.value(), age.currentText().toInt(), description.toPlainText().toStdString());
    }

    return true;
}

/**
 * \brief Окно добавления зала
 * \return true, если зал добавлен, иначе false
 */
static bool hallDialog(QWidget* parent, Cinema& cinema)
{
    QDialog dialog(parent);
    dialog.setWindowTitle("Новый зал");

    QFormLayout form(&dialog);

    QLineEdit name;
    QSpinBox rows;
    QSpinBox seats;
    QSpinBox vipRows;

    rows.setRange(1, 30);
    seats.setRange(1, 30);
    vipRows.setRange(0, 8);

    rows.setValue(8);
    seats.setValue(8);
    vipRows.setValue(2);

    QObject::connect(&rows, &QSpinBox::valueChanged, &vipRows, &QSpinBox::setMaximum);

    form.addRow("Название:", &name);
    form.addRow("Количество рядов:", &rows);
    form.addRow("Мест в ряду:", &seats);
    form.addRow("VIP-рядов:", &vipRows);

    if (!confirmForm(dialog, form)) return false;

    cinema.addHall(name.text().trimmed().toStdString(), rows.value(), seats.value(),vipRows.value());

    return true;
}

/**
 * \brief Окно добавления сеанса
 * \return true, если сеанс добавлен, иначе false
 */
static bool sessionDialog(QWidget* parent, Cinema& cinema)
{
    if (cinema.getMovies().empty() || cinema.getHalls().empty())
        throw std::logic_error("Сначала добавьте фильмы и залы");

    QDialog dialog(parent);
    dialog.setWindowTitle("Новый сеанс");

    QFormLayout form(&dialog);

    QComboBox movies;
    QComboBox halls;
    QDateEdit date(QDate::currentDate());
    QTimeEdit time(QTime(12, 0));
    QDoubleSpinBox standardPrice;
    QDoubleSpinBox vipPrice;

    standardPrice.setRange(1, 100000);
    vipPrice.setRange(1, 100000);

    standardPrice.setValue(500);
    vipPrice.setValue(800);

    for (const Movie& movie : cinema.getMovies())
    {
        movies.addItem(QString::fromStdString(movie.getTitle()),movie.getId());
    }

    for (const Hall& hall : cinema.getHalls())
    {
        halls.addItem(QString::fromStdString(hall.getName()), hall.getId());
    }

    date.setCalendarPopup(true);
    date.setDisplayFormat("dd.MM.yyyy");
    date.setDateRange(QDate(2000, 1, 1), QDate(2099, 12, 31));

    time.setDisplayFormat("HH:mm");

    form.addRow("Фильм:", &movies);
    form.addRow("Зал:", &halls);
    form.addRow("Дата:", &date);
    form.addRow("Время:", &time);
    form.addRow("Цена Standard:", &standardPrice);
    form.addRow("Цена VIP:", &vipPrice);

    if (!confirmForm(dialog, form)) return false;

    cinema.addSession(movies.currentData().toInt(),halls.currentData().toInt(),date.date().toString("yyyy-MM-dd").toStdString(),
        time.time().hour() * 60 + time.time().minute(),standardPrice.value(),vipPrice.value());

    return true;
}

/**
 * \brief Создание и запуск графического интерфейса
 * \details Вкладки: афиша, мои бронирования, администратор. Обработка действий пользователя с помощью сигналов и лямбда-функций
 * \param cinema кинотеатр
 * \param db подключение к БД
 * \return код завершения приложения
 */
int runGui(Cinema& cinema, QSqlDatabase& db)
{
    QWidget window;

    window.setWindowTitle("Кинотеатр");
    window.resize(1000, 800);

    bool isAdmin = false;

    QVBoxLayout* mainLayout = new QVBoxLayout(&window);
    QHBoxLayout* header = new QHBoxLayout;

    QLabel* heading = new QLabel("КИНОТЕАТР");
    heading->setObjectName("heading");

    QPushButton* adminButton = new QPushButton("Вход администратора");

    header->addWidget(heading);
    header->addStretch();
    header->addWidget(adminButton);

    mainLayout->addLayout(header);

    QTabWidget* tabs = new QTabWidget;
    mainLayout->addWidget(tabs);

    // вкладка афиши (выбор даты, фильма, сеанса и мест)
    QWidget* visitorPage = new QWidget;
    QVBoxLayout* visitorLayout = new QVBoxLayout(visitorPage);

    tabs->addTab(visitorPage, "Афиша");

    QComboBox* dates = new QComboBox;
    QComboBox* movies = new QComboBox;
    QComboBox* sessions = new QComboBox;

    QFormLayout* filters = new QFormLayout;

    filters->addRow("Дата:", dates);
    filters->addRow("Фильм:", movies);
    filters->addRow("Сеанс:", sessions);

    visitorLayout->addLayout(filters);

    QLabel* movieInfo = new QLabel;
    movieInfo->setWordWrap(true);
    movieInfo->setTextFormat(Qt::PlainText);
    visitorLayout->addWidget(movieInfo);

    QLabel* prices = new QLabel;
    visitorLayout->addWidget(prices);

    QLabel* screen = new QLabel("ЭКРАН");
    screen->setObjectName("screen");
    screen->setAlignment(Qt::AlignCenter);

    visitorLayout->addWidget(screen);

    QTableWidget* seats = new QTableWidget;

    seats->setEditTriggers(QAbstractItemView::NoEditTriggers);
    seats->setSelectionMode(QAbstractItemView::NoSelection);

    seats->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    seats->verticalHeader()->setDefaultSectionSize(35);

    visitorLayout->addWidget(seats, 1);

    visitorLayout->addWidget(new QLabel(
        "Розовый — Standard | Сиреневый — VIP | "
        "Малиновый — выбрано | Серый — занято"));

    QLineEdit* name = new QLineEdit;
    name->setPlaceholderText("Имя посетителя");

    QComboBox* category = new QComboBox;

    category->addItems({
        "Обычный",
        "Студенческий (-20%)",
        "Детский (-50%)"
        });

    QFormLayout* customerForm = new QFormLayout;

    customerForm->addRow("Имя:", name);
    customerForm->addRow("Категория следующего билета:", category);

    visitorLayout->addLayout(customerForm);

    QLabel* total = new QLabel("Итого: 0 р.");
    total->setObjectName("total");

    QPushButton* bookButton = new QPushButton("Забронировать");
    bookButton->setObjectName("bookButton");

    QPushButton* resetButton = new QPushButton("Сбросить выбор");

    QHBoxLayout* bookingButtons = new QHBoxLayout;

    bookingButtons->addWidget(total);
    bookingButtons->addStretch();
    bookingButtons->addWidget(resetButton);
    bookingButtons->addWidget(bookButton);

    visitorLayout->addLayout(bookingButtons);

    BookingBuilder builder(cinema);

    // вкладка поиска и отмены бронирования
    QWidget* bookingsPage = new QWidget;
    QVBoxLayout* bookingsLayout = new QVBoxLayout(bookingsPage);

    tabs->addTab(bookingsPage, "Мои бронирования");

    QSpinBox* bookingId = new QSpinBox;
    bookingId->setRange(1, std::numeric_limits<int>::max());

    QLineEdit* bookingName = new QLineEdit;

    QFormLayout* searchForm = new QFormLayout;

    searchForm->addRow("Номер бронирования:", bookingId);
    searchForm->addRow("Имя посетителя:", bookingName);

    bookingsLayout->addLayout(searchForm);

    QPushButton* searchButton = new QPushButton("Найти бронирование");

    QPlainTextEdit* bookingInfo = new QPlainTextEdit;
    bookingInfo->setReadOnly(true);

    QPushButton* cancelBookingButton = new QPushButton("Отменить бронирование");

    cancelBookingButton->setEnabled(false);

    bookingsLayout->addWidget(searchButton);
    bookingsLayout->addWidget(bookingInfo);
    bookingsLayout->addWidget(cancelBookingButton);

    // вкладка администратора
    QWidget* adminPage = new QWidget;
    QVBoxLayout* adminLayout = new QVBoxLayout(adminPage);

    int adminIndex = tabs->addTab(adminPage, "Администратор");

    tabs->setTabVisible(adminIndex, false);

    QPlainTextEdit* adminList = new QPlainTextEdit;
    adminList->setReadOnly(true);

    adminLayout->addWidget(adminList);

    QPushButton* addMovieButton = new QPushButton("Добавить фильм");
    QPushButton* editMovieButton = new QPushButton("Изменить фильм");
    QPushButton* removeMovieButton = new QPushButton("Удалить фильм");
    QPushButton* addHallButton = new QPushButton("Добавить зал");
    QPushButton* addSessionButton = new QPushButton("Добавить сеанс");
    QPushButton* cancelSessionButton = new QPushButton("Отменить сеанс");
    QPushButton* adminCancelBooking = new QPushButton("Отменить бронирование");

    QGridLayout* adminButtons = new QGridLayout;

    adminButtons->addWidget(addMovieButton, 0, 0);
    adminButtons->addWidget(editMovieButton, 0, 1);
    adminButtons->addWidget(removeMovieButton, 0, 2);

    adminButtons->addWidget(addHallButton, 1, 0);
    adminButtons->addWidget(addSessionButton, 1, 1);
    adminButtons->addWidget(cancelSessionButton, 1, 2);

    adminButtons->addWidget(adminCancelBooking, 2, 0, 1, 3);

    adminLayout->addLayout(adminButtons);

    // обработка исключений с выводом сообщения об ошибке
    auto guarded = [&](auto action)
        {
            try
            {
                action();
            }
            catch (const std::exception& e)
            {
                QMessageBox::warning(
                    &window, "Ошибка", QString::fromUtf8(e.what()));
            }
        };

    // обновление схемы зала, цен и кол-ва свободных мест, сброс выбора
    auto updateSeats = [&]()
        {
            builder.reset();

            seats->clearContents();
            seats->setRowCount(0);
            seats->setColumnCount(0);

            total->setText("Итого: 0 р.");
            prices->clear();

            bool selected = sessions->currentIndex() >= 0;

            bookButton->setEnabled(false);
            resetButton->setEnabled(selected);

            if (!selected)
            {
                prices->setText("Нет доступных сеансов");
                screen->hide();
                return;
            }

            screen->show();

            int sessionId = sessions->currentData().toInt();

            builder.setSession(sessionId);

            const Session& session = cinema.findSession(sessionId);
            const Hall& hall = cinema.findHall(session.getHallId());

            prices->setText(
                QString("Standard: %1 | VIP: %2 | Свободно: %3")
                .arg(money(session.getBasePrice(SeatType::Standard)))
                .arg(money(session.getBasePrice(SeatType::VIP)))
                .arg(hall.getCapacity() - static_cast<int>(
                    cinema.getBookedSeats(sessionId).size())));

            seats->setRowCount(hall.getRows());
            seats->setColumnCount(hall.getSeatsPerRow());

            for (int r = 1; r <= hall.getRows(); ++r)
            {
                for (int n = 1; n <= hall.getSeatsPerRow(); ++n)
                {
                    QTableWidgetItem* item = new QTableWidgetItem;

                    showSeat(item, hall.getSeat(r, n),cinema.isSeatAvailable(sessionId, r, n));

                    seats->setItem(r - 1, n - 1, item);
                }
            }
        };

    // вывод доступных сеансов выбранного фильма на выбранную дату
    auto updateSessions = [&]()
        {
            int previousId = sessions->currentData().toInt();

            QSignalBlocker blocker(sessions);

            sessions->clear();
            movieInfo->clear();

            if (dates->currentIndex() >= 0 && movies->currentIndex() >= 0)
            {
                std::string date = dates->currentData().toString().toStdString();

                int movieId = movies->currentData().toInt();

                const Movie& movie = cinema.findMovie(movieId);

                movieInfo->setText(
                    QString("%1 | %2 мин. | %3+\n%4")
                    .arg(QString::fromStdString(movie.getGenre()))
                    .arg(movie.getDuration())
                    .arg(movie.getAgeRating())
                    .arg(QString::fromStdString(
                        movie.getDescription())));

                std::vector<const Session*> available = cinema.getSessionsByDate(date);

                std::sort(
                    available.begin(), available.end(),
                    [](const Session* first, const Session* second)
                    {
                        return first->getStartTime() < second->getStartTime();
                    });

                for (const Session* session : available)
                {
                    if (session->getMovieId() == movieId && hasFreeSeats(cinema, *session))
                    {
                        const Hall& hall = cinema.findHall(session->getHallId());

                        sessions->addItem(timeText(session->getStartTime()) + " | " +
                            QString::fromStdString(hall.getName()), session->getId());
                    }
                }
            }

            int index = sessions->findData(previousId);

            if (index >= 0) sessions->setCurrentIndex(index);

            updateSeats();
        };

    // вывод фильмов, на которые есть свободные места в выбранную дату
    auto updateMovies = [&]()
        {
            int previousId = movies->currentData().toInt();

            QSignalBlocker blocker(movies);

            movies->clear();

            if (dates->currentIndex() >= 0)
            {
                std::string date =
                    dates->currentData().toString().toStdString();

                std::set<int> movieIds;

                for (const Session* session : cinema.getSessionsByDate(date))
                {
                    if (hasFreeSeats(cinema, *session)) movieIds.insert(session->getMovieId());
                }

                for (const Movie& movie : cinema.getMovies())
                {
                    if (movieIds.count(movie.getId()) != 0)
                    {
                        movies->addItem( QString::fromStdString(movie.getTitle()), movie.getId());
                    }
                }
            }

            int index = movies->findData(previousId);

            if (index >= 0) movies->setCurrentIndex(index);

            updateSessions();
        };

    // вывод дат, на которые есть сеансы со свободными местами
    auto updateDates = [&]()
        {
            QString previousDate = dates->currentData().toString();

            QSignalBlocker blocker(dates);

            dates->clear();

            std::set<std::string> availableDates;

            for (const Session* session : cinema.getSessions())
            {
                if (hasFreeSeats(cinema, *session))
                    availableDates.insert(session->getDate());
            }

            for (const std::string& date : availableDates)
            {
                QString value = QString::fromStdString(date);

                dates->addItem(QDate::fromString(value, "yyyy-MM-dd").toString("dd.MM.yyyy"), value);
            }

            int index = dates->findData(previousDate);

            if (index >= 0) dates->setCurrentIndex(index);

            updateMovies();
        };

    // вывод информации о кинотеатре и занятости сеансов для администратора
    auto updateAdmin = [&]()
        {
            if (!isAdmin)
            {
                adminList->clear();
                return;
            }

            std::ostringstream out;

            out << "===== ФИЛЬМЫ =====\n\n";

            for (const Movie& movie : cinema.getMovies())
            {
                out << movie << "\n\n";
            }

            out << "===== ЗАЛЫ =====\n\n";

            for (const Hall& hall : cinema.getHalls())
            {
                out << hall.getId() << ". " << hall.getName() << " | " << hall.getCapacity() << " мест\n";
            }

            out << "\n===== СЕАНСЫ =====\n\n";

            for (const Session* session : cinema.getSessions())
            {
                out << sessionText(cinema, *session).toStdString();

                if (session->isCancelled())
                {
                    out << " | Отменен";
                }
                else
                {
                    const Hall& hall = cinema.findHall(session->getHallId());

                    out << " | Занято: " << cinema.getBookedSeats(session->getId()).size() << "/" << hall.getCapacity();
                }

                out << "\n";
            }

            out << "\n===== БРОНИРОВАНИЯ =====\n\n";

            for (const Booking& booking : cinema.getBookings())
            {
                out << booking << "\n\n";
            }

            adminList->setPlainText(QString::fromStdString(out.str()));
        };

    // поиск бронирования по ID и имени посетителя
    auto findVisitorBooking = [&]() -> const Booking&
        {
            for (const Booking& booking : cinema.getBookings())
            {
                if (booking.getId() == bookingId->value() && booking.getCustomerName() == bookingName->text().trimmed().toStdString())
                {
                    return booking;
                }
            }

            throw std::invalid_argument("Бронирование не найдено");
        };

    // сброс результата поиска бронирования
    auto clearSearch = [&]()
        {
            bookingInfo->clear();
            cancelBookingButton->setEnabled(false);
        };

    // вывод найденного бронирования
    auto showBooking = [&]()
        {
            clearSearch();

            const Booking& booking = findVisitorBooking();

            std::ostringstream out;

            out << booking;

            bookingInfo->setPlainText(QString::fromStdString(out.str()));

            cancelBookingButton->setEnabled(booking.isActive());
        };

    // обновление вкладок после изменения данных
    auto refresh = [&]()
        {
            updateDates();
            updateAdmin();
            clearSearch();
        };

    // сохранение данных, при ошибке восстановление из БД
    auto save = [&]()
        {
            try
            {
                saveDatabase(cinema, db);
            }
            catch (...)
            {
                builder.reset();

                try
                {
                    loadDatabase(cinema, db);
                    refresh();
                }
                catch (...)
                {
                    QApplication::exit(1);
                    throw;
                }

                throw;
            }

            refresh();
        };

    // обновление афиши при смене даты, фильма или сеанса
    QObject::connect(
        dates, &QComboBox::currentIndexChanged,
        &window, [&](int)
        {
            guarded(updateMovies);
        });

    QObject::connect(
        movies, &QComboBox::currentIndexChanged,
        &window, [&](int)
        {
            guarded(updateSessions);
        });

    QObject::connect(
        sessions, &QComboBox::currentIndexChanged,
        &window, [&](int)
        {
            guarded(updateSeats);
        });

    // выбор или снятие выбора места с пересчётом стоимости
    QObject::connect(
        seats, &QTableWidget::cellClicked,
        &window, [&](int r, int n)
        {
            guarded([&]()
                {
                    int sessionId = sessions->currentData().toInt();

                    if (!cinema.isSeatAvailable(sessionId, r + 1, n + 1))
                        throw std::logic_error("Место уже занято");

                    const Session& session = cinema.findSession(sessionId);

                    const Seat& seat = cinema.findHall(session.getHallId()).getSeat(r + 1, n + 1);

                    QTableWidgetItem* item = seats->item(r, n);

                    if (item->data(Qt::UserRole).toBool())
                    {
                        builder.removeSeat(r + 1, n + 1);
                        showSeat(item, seat, true);
                    }
                    else
                    {
                        TicketType type = static_cast<TicketType>(category->currentIndex());

                        builder.addSeat(r + 1, n + 1, type);

                        item->setData(Qt::UserRole, true);
                        item->setBackground(QBrush(QColor("#b65c8c")));
                        item->setForeground(QBrush(QColor("#ffffff")));

                        QString text = QString::number(n + 1);

                        if (type == TicketType::Student) text += " (Ст)";
                        else if (type == TicketType::Child) text += " (Д)";

                        item->setText(text);
                    }

                    total->setText("Итого: " + money(builder.getTotalPrice()));

                    bool selected = false;

                    for (int row = 0; row < seats->rowCount(); ++row)
                    {
                        for (int col = 0; col < seats->columnCount(); ++col)
                        {
                            if (seats->item(row, col) ->data(Qt::UserRole).toBool())
                            {
                                selected = true;
                            }
                        }
                    }

                    bookButton->setEnabled(selected);
                });
        });

    // подтверждение бронирования и сохранение в БД
    QObject::connect(
        bookButton, &QPushButton::clicked,
        &window, [&]()
        {
            guarded([&]()
                {
                    QString customer = name->text().trimmed();

                    builder.setCustomerName(customer.toStdString());

                    if (QMessageBox::question(
                        &window, "Подтверждение",
                        "Стоимость: " + money(builder.getTotalPrice()) +
                        "\nПодтвердить бронирование?")
                        != QMessageBox::Yes)
                    {
                        return;
                    }

                    int id = builder.build();

                    save();

                    name->clear();

                    bookingId->setValue(id);
                    bookingName->setText(customer);

                    showBooking();

                    tabs->setCurrentWidget(bookingsPage);

                    QMessageBox::information(
                        &window, "Успешно",
                        QString("Бронирование №%1 создано.\n"
                            "Сохраните его номер.").arg(id));
                });
        });

    // сброс выбранных мест
    QObject::connect(
        resetButton, &QPushButton::clicked,
        &window, [&]()
        {
            guarded(updateSeats);
        });

    // поиск бронирования
    QObject::connect(
        searchButton, &QPushButton::clicked,
        &window, [&]()
        {
            guarded(showBooking);
        });

    QObject::connect(
        bookingId, &QSpinBox::valueChanged,
        &window, [&](int)
        {
            clearSearch();
        });

    QObject::connect(
        bookingName, &QLineEdit::textChanged,
        &window, [&](const QString&)
        {
            clearSearch();
        });

    // отмена бронирования посетителем
    QObject::connect(
        cancelBookingButton, &QPushButton::clicked,
        &window, [&]()
        {
            guarded([&]()
                {
                    int id = findVisitorBooking().getId();

                    if (QMessageBox::question(
                        &window, "Отмена",
                        "Отменить бронирование?")
                        == QMessageBox::Yes)
                    {
                        cinema.cancelBooking(id);
                        save();
                        showBooking();
                    }
                });
        });

    // вход и выход из режима администратора
    QObject::connect(
        adminButton, &QPushButton::clicked,
        &window, [&]()
        {
            guarded([&]()
                {
                    if (isAdmin)
                    {
                        isAdmin = false;

                        tabs->setCurrentWidget(visitorPage);
                        tabs->setTabVisible(adminIndex, false);

                        adminButton->setText("Вход администратора");

                        updateAdmin();
                        return;
                    }

                    bool ok;

                    QString password = QInputDialog::getText(
                        &window,
                        "Вход администратора",
                        "Пароль:",
                        QLineEdit::Password,
                        QString(),
                        &ok);

                    if (!ok)
                        return;

                    if (password != "admin")
                    {
                        QMessageBox::warning(
                            &window, "Ошибка", "Неверный пароль");

                        return;
                    }

                    isAdmin = true;

                    tabs->setTabVisible(adminIndex, true);
                    tabs->setCurrentWidget(adminPage);

                    adminButton->setText("Выйти из режима администратора");

                    updateAdmin();
                });
        });

    // диалог ввода ID объекта для администратора
    auto requestId = [&](const QString& text, bool& ok)
        {
            return QInputDialog::getInt(&window, "Администратор", text, 1, 1, std::numeric_limits<int>::max(), 1, &ok);
        };

    // обработка действий администратора
    auto adminAction = [&](int action)
        {
            guarded([&]()
                {
                    if (!isAdmin) throw std::logic_error("Доступ запрещен");

                    bool changed = false;
                    bool ok;

                    switch (action)
                    {
                    case 1:
                        changed = movieDialog(&window, cinema, 0);
                        break;

                    case 2:
                    {
                        int id = requestId("ID фильма:", ok);

                        if (ok) changed = movieDialog(&window, cinema, id);

                        break;
                    }

                    case 3:
                    {
                        int id = requestId("ID фильма:", ok);

                        if (ok && QMessageBox::question(&window, "Удаление", "Удалить фильм?") == QMessageBox::Yes)
                        {
                            cinema.removeMovie(id);
                            changed = true;
                        }

                        break;
                    }

                    case 4:
                        changed = hallDialog(&window, cinema);
                        break;

                    case 5:
                        changed = sessionDialog(&window, cinema);
                        break;

                    case 6:
                    {
                        int id = requestId("ID сеанса:", ok);

                        if (ok && QMessageBox::question(&window, "Отмена", "Отменить сеанс и связанные бронирования?") == QMessageBox::Yes)
                        {
                            cinema.cancelSession(id);
                            changed = true;
                        }

                        break;
                    }

                    case 7:
                    {
                        int id = requestId("ID бронирования:", ok);

                        if (ok && QMessageBox::question(&window, "Отмена", "Отменить бронирование?") == QMessageBox::Yes)
                        {
                            cinema.cancelBooking(id);
                            changed = true;
                        }

                        break;
                    }
                    }

                    if (changed)
                        save();
                });
        };

    QObject::connect(addMovieButton, &QPushButton::clicked,&window, [&]() { adminAction(1); });
    QObject::connect(editMovieButton, &QPushButton::clicked,&window, [&]() { adminAction(2); });
    QObject::connect(removeMovieButton, &QPushButton::clicked,&window, [&]() { adminAction(3); });
    QObject::connect(addHallButton, &QPushButton::clicked,&window, [&]() { adminAction(4); });
    QObject::connect(addSessionButton, &QPushButton::clicked,&window, [&]() { adminAction(5); });
    QObject::connect(cancelSessionButton, &QPushButton::clicked,&window, [&]() { adminAction(6); });
    QObject::connect(adminCancelBooking, &QPushButton::clicked,&window, [&]() { adminAction(7); });

    // оформление интерфейса (цвета, шрифты, кнопки)
    window.setStyleSheet(R"(
    QWidget {
        background-color: #fff5f8;
        color: #624755;
        font-family: "Segoe UI";
        font-size: 14px;
    }

    QLabel#heading {
        font-size: 30px;
        font-weight: bold;
        color: #a04470;
        padding: 10px;
    }

    QLabel#screen {
        background-color: #eed3e0;
        color: #9b5878;
        border-radius: 8px;
        padding: 8px;
        margin: 8px;
    }

    QLabel#total {
        font-size: 23px;
        font-weight: bold;
        color: #a04470;
    }

    QPushButton {
        background-color: #f2d7e3;
        color: #8e4567;
        border: 1px solid #e9c8d8;
        border-radius: 8px;
        padding: 10px;
        font-weight: 500;
    }

    QPushButton:hover {
        background-color: #ecc0d5;
        border-color: #dba4bf;
    }

    QPushButton:pressed {
        background-color: #dfa6c2;
    }

    QPushButton:disabled {
        color: #b9a3ae;
        background-color: #f5eaf0;
        border-color: #ebdfe5;
    }

    QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox,
    QDateEdit, QTimeEdit, QTextEdit, QPlainTextEdit {
        background-color: #ffffff;
        color: #624755;
        border: 1px solid #e9c8d8;
        border-radius: 7px;
        padding: 7px;
        selection-background-color: #dca5c2;
        selection-color: #ffffff;
    }

    QLineEdit:focus, QComboBox:focus,
    QSpinBox:focus, QTextEdit:focus {
        border: 1px solid #b65c8c;
    }

    QComboBox QAbstractItemView {
        background-color: #ffffff;
        color: #624755;
        selection-background-color: #ecc0d5;
        selection-color: #794660;
        border: 1px solid #e9c8d8;
    }

    QTabWidget::pane {
        background-color: #fff5f8;
        border: 1px solid #e9c8d8;
        border-radius: 8px;
    }

    QTabBar::tab {
        background-color: #f8e2ec;
        color: #9b5878;
        border: 1px solid #e9c8d8;
        border-top-left-radius: 8px;
        border-top-right-radius: 8px;
        padding: 12px 25px;
        margin-right: 3px;
    }

    QTabBar::tab:selected {
        background-color: #ecc0d5;
        color: #8e365e;
        font-weight: bold;
    }

    QTabBar::tab:hover {
        background-color: #f0c9db;
    }

    QTableWidget {
        background-color: #fff5f8;
        gridline-color: #ffffff;
        border: none;
    }

    QHeaderView::section {
        background-color: #f8e2ec;
        color: #9b5878;
        padding: 5px;
        border: 1px solid #fff5f8;
    }

    QTableCornerButton::section {
        background-color: #f8e2ec;
        border: none;
    }

    QScrollBar:vertical {
        background-color: #fff5f8;
        width: 10px;
    }

    QScrollBar::handle:vertical {
        background-color: #dba4bf;
        border-radius: 5px;
        min-height: 20px;
    }

    QScrollBar::add-line:vertical,
    QScrollBar::sub-line:vertical {
        height: 0px;
    }

    QPushButton#bookButton {
        background-color: #b65c8c;
        color: #ffffff;
        font-weight: bold;
        border: none;
    }

    QPushButton#bookButton:hover {
        background-color: #a04470;
    }

    QPushButton#bookButton:disabled {
        background-color: #e6ceda;
        color: #ffffff;
    }
)");

    refresh();

    window.show();

    return QApplication::exec();
}