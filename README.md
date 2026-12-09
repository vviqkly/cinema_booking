# cinema_booking
Курсовой проект "Система бронирования мест в небольшом кинотеатре"

# Требования
1. C++17;
2. CMake 3.21 или выше;
3. Qt 6.2 или выше (Core, Widgets, Sql, драйвер QSQLITE);

# Сборка
Из корневой директории:
```bash
cmake -S . -B build
cmake --build build --config Debug
```
Если Qt не найден, необходимо указать путь к нему через -DCMAKE_PREFIX_PATH.

# Запуск
1. Графический интерфейс:
```bash
.\build\Debug\cinema.exe
```
2. Консольный интерфейс:
```bash
.\build\Debug\cinema_console.exe
```
База данных cinema.db находится в корневой директории.
Пароль администратора: admin.
