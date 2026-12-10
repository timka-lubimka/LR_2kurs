
# Лабораторная работа №5. Наследование. Полиморфизм

**Вариант 2 — «Скачки»**  
**Выполнил:** Рыкун Тимур Дмитриевич, группа АБ-520  
**Язык программирования:** C++17  
**Платформы:** Linux, Windows

## Описание программы

Программа моделирует скачки и состоит из двух приложений: `Organizer` и `Horse`. Организатор создаёт дорожки, управляет гонкой и выводит её результаты. Каждая лошадь запускается отдельным процессом, занимает свободную дорожку и перемещается через случайные промежутки времени.

Для взаимодействия процессов используются файловая проекция в память, динамическая библиотека, семафор для ограничения числа участников, мьютексы для защиты общих данных и консоли, а также сигналы начала, окончания и остановки гонки.

Наследование и полиморфизм реализованы в классах `Runner` и `RandomRunner`. Виртуальный метод `delayMs()` определяет задержку между перемещениями лошади. Реализация соответствует принципу паттерна «Стратегия»: алгоритм движения использует общий интерфейс выбора задержки.

## Структура проекта

```text
include/
  race_model.h        — структуры данных и объявления правил гонки
  race_shared.h       — интерфейс динамической библиотеки
  race_screen.h       — интерфейс вывода гонки
src/
  organizer.cpp       — управление гонкой
  horse.cpp           — подключение и движение лошади
  race_model.cpp      — правила гонки
  race_shared.cpp     — операции с общей памятью
  ipc.h               — интерфейс межпроцессного взаимодействия
  ipc_linux.cpp       — реализация для Linux
  ipc_windows.cpp     — реализация для Windows
  race_screen.cpp     — отображение дорожек и результатов
  terminal_input.h    — интерфейс обработки команд
  terminal_input.cpp  — обработка команд пользователя
CMakeLists.txt        — конфигурация сборки
README.md             — описание и инструкция по запуску
```

## Сборка

Все команды выполняются из корневой папки проекта. Для сборки необходим компилятор с поддержкой C++17.

### Linux (GCC)

```bash
mkdir -p build
g++ -std=c++17 -Iinclude -Isrc -fPIC -shared src/race_shared.cpp src/race_model.cpp src/ipc_linux.cpp -pthread -o build/libRaceShared.so
g++ -std=c++17 -Iinclude -Isrc src/organizer.cpp src/terminal_input.cpp src/race_screen.cpp src/race_model.cpp -Lbuild -lRaceShared -Wl,-rpath,'$ORIGIN' -pthread -o build/Organizer
g++ -std=c++17 -Iinclude src/horse.cpp -Lbuild -lRaceShared -Wl,-rpath,'$ORIGIN' -pthread -o build/Horse
```

### Windows (MinGW-w64, CMD)

```cmd
mkdir build
g++ -std=c++17 -DRACE_SHARED_BUILD -Iinclude -Isrc -shared src/race_shared.cpp src/ipc_windows.cpp src/race_model.cpp -o build/RaceShared.dll -Wl,--out-implib,build/libRaceShared.a
g++ -std=c++17 -Iinclude -Isrc src/organizer.cpp src/terminal_input.cpp src/race_screen.cpp src/race_model.cpp -Lbuild -lRaceShared -o build/Organizer.exe
g++ -std=c++17 -Iinclude src/horse.cpp -Lbuild -lRaceShared -o build/Horse.exe
```

### Альтернативная сборка через CMake

При наличии CMake вместо ручной компиляции можно выполнить следующие команды (для Windows с MinGW используется генератор `MinGW Makefiles`):

```bash
cmake -S . -B build
cmake --build build
```

## Запуск

Организатор и участники запускаются из одной папки проекта в разных терминалах. Повторная сборка не требуется.

### Linux

Терминал №1:

```bash
./build/Organizer 3 30
```

Терминал №2:

```bash
./build/Horse &
./build/Horse &
./build/Horse &
wait
```

### Windows (CMD)

Терминал №1:

```cmd
.\build\Organizer.exe 3 30
```

Терминал №2:

```cmd
start "" ".\build\Horse.exe"
start "" ".\build\Horse.exe"
start "" ".\build\Horse.exe"
```

При сборке генератором Visual Studio исполняемые файлы могут находиться в `build\Debug` или `build\Release`.

Первый аргумент организатора — количество дорожек (1–8), второй — длина дорожки (10–55). По умолчанию используются 4 дорожки длиной 30 шагов.

Гонка начинается автоматически после заполнения всех дорожек. Клавиша Enter позволяет начать гонку досрочно при наличии хотя бы одного участника. Для остановки используется `Q` в Windows или `q` и Enter в Linux.

## Проверка работы

| Сценарий | Ожидаемый результат |
| --- | --- |
| Запуск трёх лошадей при трёх дорожках | Автоматическое начало гонки |
| Запуск одной лошади и нажатие Enter | Досрочное начало гонки |
| Подключение лишнего участника | Отказ в подключении |
| Остановка гонки | Завершение работы участников |
| Достижение финиша | Определение победителя и завершение гонки |
| Запуск лошади без организатора | Сообщение об ошибке |

Ручная сборка GCC и запуск гонки с несколькими процессами проверены на Linux. Реализация для Windows предусмотрена, но её запуск отдельно не проверялся.
