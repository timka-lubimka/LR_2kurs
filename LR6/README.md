# ЛР6 — система управления доставкой еды



## Сборка на Windows с MSYS2 UCRT64

```powershell
C:\msys64\usr\bin\pacman.exe -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-postgresql
.\build.ps1
```

CMake не используется. При запуске `libpq.dll` должен находиться в `PATH`; обычно достаточно добавить `C:\msys64\ucrt64\bin`.

## Подготовка БД и запуск

Нужен запущенный PostgreSQL. Создайте пустую БД, например `food_delivery_lr6`, затем в PowerShell:

```powershell
$env:PATH = 'C:\msys64\ucrt64\bin;' + $env:PATH
$env:PGPASSWORD = 'ваш_пароль'
psql -U postgres -h localhost -d food_delivery_lr6 -f sql/001_schema.sql
psql -U postgres -h localhost -d food_delivery_lr6 -f sql/002_seed.sql
$env:DATABASE_URL = 'host=localhost port=5432 dbname=food_delivery_lr6 user=postgres password=ваш_пароль'
chcp 65001
.\lr6.exe
```

## Go-версия

Go-код находится в папке `go`. Он работает с той же базой и теми же таблицами. Для сборки нужен установленный Go, MSYS2 UCRT64 с PostgreSQL и C-компилятором. Внешние Go-пакеты не скачиваются: соединение использует установленную `libpq` через cgo.

После создания базы и установки `DATABASE_URL`, как показано выше:

```powershell
cd C:\proga_2kurs\LR6\go
$env:PATH = 'C:\msys64\ucrt64\bin;' + $env:PATH
go run .
```

Собрать отдельный файл можно командой `go build -o lr6_go.exe .`. SQL-файлы из `sql` достаточно выполнить один раз: если база уже подготовлена для C++-версии, повторять их для Go не нужно. Чтобы показывать обе версии с одинаковыми начальными данными, создайте для второй версии отдельную пустую БД и примените к ней ту же схему и `002_seed.sql`.

`002_seed.sql` выполняется **один раз в пустой БД**. В нём заданы ID 1 и 2. Для повторной загрузки создайте новую пустую БД. Для реального пароля используйте своё значение; не записывайте его в файлы проекта.



## Структура

- `include/*.h` — объявления.
- `src/db.cpp` — соединение и параметризованные SQL-вызовы.
- `src/catalog.cpp` — справочники клиентов, ресторанов, блюд, курьеров.
- `src/orders.cpp` — заказ, статусы и отчёты.
- `src/menu.cpp` — консольное меню.
- `sql/001_schema.sql` — таблицы и ограничения.
- `sql/002_seed.sql` — демонстрационные данные.
- `sql/queries.sql` — десять запросов для отчёта.

Схема связей: `customers → orders ← restaurants → dishes`; `couriers → orders → order_items ← dishes`. Сторона со стрелкой хранит первичный ключ, другая — внешний. Курьер в заказе может отсутствовать.
