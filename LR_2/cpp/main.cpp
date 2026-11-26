#include "baseball.h"
#include "hash_task.h"
#include "lru_task.h"
#include "right_view.h"
#include "set_commands.h"
#include "set_partition.h"
#include "subsets.h"
#include <iostream>
#include <limits>
#ifdef _WIN32
#include <windows.h>
#endif
#include <stdexcept>
#include <string>

static void showMenu() {
    std::cout << "\nЛАБОРАТОРНАЯ РАБОТА №2 — ВАРИАНТ 19\n"
              << "1. Бейсбол\n"
              << "2. Множество\n"
              << "3. Разбиение на группы с равной суммой\n"
              << "4. Все подмножества\n"
              << "5. Правый вид дерева\n"
              << "6. Хеширование\n"
              << "7. LRU-кэш\n"
              << "0. Выход\n"
              << "Выберите задание: ";
}

static void runMenu() {
    while (true) {
        showMenu();
        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) return;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Введите число от 0 до 7.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (choice == 0) return;
        try {
            switch (choice) {
            case 1:
                std::cout << "Введите список [5, 2, C, D, +] или количество операций и сами операции:\n";
                baseball(std::cin, std::cout);
                break;
            case 2: {
                std::string file, query;
                std::cout << "Введите имя файла множества:\n";
                if (!std::getline(std::cin, file)) return;
                std::cout << "Введите SETADD значение, SETDEL значение или SET_AT значение:\n";
                if (!std::getline(std::cin, query)) return;
                set_commands(file, query, std::cout);
                continue;
            }
            case 3:
                std::cout << "Введите количество чисел, сумму одной группы, затем различные натуральные числа:\n";
                set_partition(std::cin, std::cout);
                break;
            case 4:
                std::cout << "Введите количество элементов (0–20), затем различные элементы:\n";
                subsets(std::cin, std::cout);
                break;
            case 5:
                std::cout << "Введите количество чисел, затем значения для вставки в дерево:\n";
                right_view(std::cin, std::cout);
                break;
            case 6:
                std::cout << "Введите число пар, затем пары ключ значение. Затем число команд и команды SET ключ значение, GET ключ или DEL ключ:\n";
                hash_task(std::cin, std::cout);
                break;
            case 7:
                std::cout << "Введите вместимость кэша и количество команд. Затем команды SET ключ значение или GET ключ:\n";
                lru_task(std::cin, std::cout);
                break;
            default:
                std::cout << "Введите число от 0 до 7.\n";
                continue;
            }
        } catch (const std::exception& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
            if (choice == 2) continue;
        }
        if (std::cin.eof()) return;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main(int argc, char **argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        if (argc < 2) {
            runMenu();
            return 0;
        }
        std::string task = argv[1];
        if (task == "baseball") {
            baseball(std::cin, std::cout);
        } else if (task == "set_commands") {
            std::string file, query;
            for (int i = 2; i < argc; i++) {
                std::string argument = argv[i];
                if (argument == "--file" && i + 1 < argc) {
                    file = argv[++i];
                } else if (argument == "--query" && i + 1 < argc) {
                    query = argv[++i];
                }
            }
            if (file.empty() || query.empty()) {
                throw std::runtime_error("set_commands needs --file and --query");
            }
            set_commands(file, query, std::cout);
        } else if (task == "set_partition") {
            set_partition(std::cin, std::cout);
        } else if (task == "subsets") {
            subsets(std::cin, std::cout);
        } else if (task == "right_view") {
            right_view(std::cin, std::cout);
        } else if (task == "hash_task") {
            hash_task(std::cin, std::cout);
        } else if (task == "lru_task") {
            lru_task(std::cin, std::cout);
        } else {
            throw std::runtime_error("Unknown task");
        }
    } catch (const std::exception &error) {
        std::cerr << "ERROR: " << error.what() << '\n';
        return 1;
    }
}
