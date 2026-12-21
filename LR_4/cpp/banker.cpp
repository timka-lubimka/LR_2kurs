#include "lab.h"
#include <array>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
constexpr int limit = 100;
using Row = std::array<int, limit>;

struct Banker {
    int processes = 5;
    int resources = 3;
    Row available{3, 3, 2};
    Row allocated[limit]{{0, 1, 0}, {2, 0, 0}, {3, 0, 2}, {2, 1, 1}, {0, 0, 2}};
    Row maximum[limit]{{7, 5, 3}, {3, 2, 2}, {9, 0, 2}, {2, 2, 2}, {4, 3, 3}};

    Row need(int p) const {
        Row missing{};
        for (int j = 0; j < resources; ++j) {
            missing[j] = maximum[p][j] - allocated[p][j];
        }
        return missing;
    }

    bool fits(const Row& wanted, const Row& free) const {
        for (int j = 0; j < resources; ++j) {
            if (wanted[j] > free[j]) return false;
        }
        return true;
    }

    std::string show(const Row& row) const {
        std::string text = "[";
        for (int j = 0; j < resources; ++j) {
            if (j > 0) text += " ";
            text += std::to_string(row[j]);
        }
        return text + "]";
    }

    bool readRow(Row& row) const {
        for (int j = 0; j < resources; ++j) {
            if (!(std::cin >> row[j]) || row[j] < 0 || row[j] > 1000000) {
                std::cout << "Введите целые числа от 0 до 1000000.\n";
                return false;
            }
        }
        return true;
    }

    bool readData() {
        std::cout << "Число процессов и число видов ресурсов (от 1 до 100)\n> ";
        if (!(std::cin >> processes >> resources)) return false;
        if (processes < 1 || processes > limit || resources < 1 || resources > limit) {
            std::cout << "Оба числа должны быть от 1 до 100.\n";
            return false;
        }
        std::cout << "В каждой строке введите " << resources << " чисел.\nСвободно > ";
        if (!readRow(available)) return false;
        for (int p = 0; p < processes; ++p) {
            std::cout << "P" << p << "  Уже выдано > ";
            if (!readRow(allocated[p])) return false;
            std::cout << "P" << p << "  Максимум   > ";
            if (!readRow(maximum[p])) return false;
            if (!fits(allocated[p], maximum[p])) {
                std::cout << "Выдано больше максимума.\n";
                return false;
            }
        }
        return true;
    }

    bool checkSafety() const {
        Row work = available;
        bool finished[limit]{};
        int completed = 0;
        std::string order;

        std::cout << "\nСвободно " << show(work) << "\n";
        for (int p = 0; p < processes; ++p) {
            std::cout << "P" << p << "  Выдано " << show(allocated[p])
                      << "  Максимум " << show(maximum[p])
                      << "  Ещё нужно " << show(need(p)) << "\n";
        }

        std::cout << "\nПроверяем, кто сможет завершиться\n";
        while (completed < processes) {
            bool progress = false;
            for (int p = 0; p < processes; ++p) {
                if (finished[p] || !fits(need(p), work)) continue;

                for (int j = 0; j < resources; ++j) work[j] += allocated[p][j];
                finished[p] = true;
                progress = true;
                if (completed > 0) order += " -> ";
                order += "P" + std::to_string(p);
                ++completed;
                std::cout << completed << ". P" << p << " вернёт " << show(allocated[p])
                          << "  Свободно станет " << show(work) << "\n";
            }
            if (!progress) {
                std::cout << "Оставшимся процессам не хватает ресурсов. Безопасного порядка нет.\n";
                return false;
            }
        }
        std::cout << "Безопасный порядок  " << order << "\n";
        return true;
    }

    void request(int p, const Row& amount) {
        if (!fits(amount, need(p))) {
            std::cout << "Отказ. Запрос превышает потребность P" << p << ".\n";
            return;
        }
        if (!fits(amount, available)) {
            std::cout << "Отказ. Свободно только " << show(available) << ".\n";
            return;
        }

        Banker trial = *this;
        for (int j = 0; j < resources; ++j) {
            trial.available[j] -= amount[j];
            trial.allocated[p][j] += amount[j];
        }
        std::cout << "\nПроверка возможной выдачи " << show(amount) << " процессу P" << p << "\n";
        if (trial.checkSafety()) {
            *this = trial;
            std::cout << "Запрос одобрен. ";
        } else {
            std::cout << "Запрос отклонён. ";
        }
        std::cout << "Сейчас свободно " << show(available) << ".\n";
    }
};

void bankerMenu() {
    Banker bank;
    std::cout << "\nАлгоритм банкира\n1. Готовый пример\n2. Ввести данные\n0. Назад\n> ";
    int mode;
    if (!(std::cin >> mode) || (mode != 1 && mode != 2)) return;
    if (mode == 2 && !bank.readData()) return;
    bank.checkSafety();

    while (true) {
        std::cout << "\nКто запрашивает ресурсы? Номер от 0 до " << bank.processes - 1
                  << ", -1 для выхода\n> ";
        int p;
        if (!(std::cin >> p) || p == -1) return;
        if (p < 0 || p >= bank.processes) {
            std::cout << "Такого процесса нет.\n";
            continue;
        }
        std::cout << "P" << p << " ещё нужно " << bank.show(bank.need(p))
                  << ". Сколько выдать? Введите " << bank.resources << " чисел\n> ";
        Row amount{};
        if (!bank.readRow(amount)) return;
        bank.request(p, amount);
    }
}
}

void runBanker() {
#ifdef _WIN32
    const auto previousCodePage = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);
#endif
    bankerMenu();
#ifdef _WIN32
    std::cout.flush();
    SetConsoleOutputCP(previousCodePage);
#endif
}
