#include "lab.h"
#include "employee.h"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <thread>
#include <unordered_map>
#include <memory>

namespace {
struct Total {
    std::int64_t sum = 0;
    std::int64_t count = 0;
};
using Totals = std::unordered_map<std::string, Total>;
struct Indexes {
    std::unique_ptr<std::size_t[]> values;
    std::size_t count = 0;
};

template<class Function>
void processParts(std::size_t size, std::size_t parts, bool parallel, Function process) {
    if (!parallel) {
        process(std::size_t{0}, std::size_t{0}, size);
        return;
    }
    auto threads = std::make_unique<std::jthread[]>(parts);
    for (std::size_t i = 0; i < parts; ++i) {
        threads[i] = std::jthread(process, i, size * i / parts, size * (i + 1) / parts);
    }
}

Indexes aboveAverage(const Employee* employees, std::size_t count, int workers, bool parallel) {
    auto parts = std::min<std::size_t>(workers, std::max<std::size_t>(1, count));
    auto local = std::make_unique<Totals[]>(parts);
    processParts(count, parts, parallel, [&](auto part, auto begin, auto end) {
        for (auto i = begin; i < end; ++i) {
            const auto& employee = employees[i];
            auto& total = local[part][employee.department];
            total.sum += employee.salary;
            ++total.count;
        }
    });
    Totals combined;
    for (std::size_t part = 0; part < parts; ++part) {
        for (const auto& [department, subtotal] : local[part]) {
            auto& total = combined[department];
            total.sum += subtotal.sum;
            total.count += subtotal.count;
        }
    }
    const auto& totals = combined;
    auto matches = std::make_unique<Indexes[]>(parts);
    for (std::size_t part = 0; part < parts; ++part) matches[part].values = std::make_unique<std::size_t[]>(count * (part + 1) / parts - count * part / parts);
    processParts(count, parts, parallel, [&](auto part, auto begin, auto end) {
        for (auto i = begin; i < end; ++i) {
            const auto& employee = employees[i];
            const auto& total = totals.at(employee.department);
            if (employee.salary * total.count > total.sum) matches[part].values[matches[part].count++] = i;
        }
    });
    Indexes result;
    result.values = std::make_unique<std::size_t[]>(count);
    for (std::size_t part = 0; part < parts; ++part) {
        for (std::size_t j = 0; j < matches[part].count; ++j) result.values[result.count++] = matches[part].values[j];
    }
    return result;
}
}

void runEmployees() {
    int count, workers, mode;
    std::cout << "Employees (0..1000000), threads (1..64), input (1 manual, 2 generated)\n> ";
    if (!(std::cin >> count >> workers >> mode)) return;
    if (count < 0 || count > 1000000 || workers < 1 || workers > 64 || (mode != 1 && mode != 2)) {
        std::cout << "Invalid parameters\n";
        return;
    }
    auto employees = std::make_unique<Employee[]>(count);
    std::mt19937 random(19);
    std::uniform_int_distribution<int> salary(30000, 200000);
    for (int i = 0; i < count; ++i) {
        Employee employee;
        if (mode == 1) {
            std::cout << "Name, position, department (quote fields with spaces), salary in whole units\n> ";
            if (!(std::cin >> std::quoted(employee.name) >> std::quoted(employee.position)
                          >> std::quoted(employee.department) >> employee.salary)) return;
            if (employee.department.empty() || employee.salary < 0 || employee.salary > 1000000000) {
                std::cout << "Invalid department or salary\n";
                return;
            }
        } else {
            employee = {"Employee " + std::to_string(i + 1), "Specialist",
                        "Department " + std::to_string(i % 10 + 1), salary(random)};
        }
        employees[i] = std::move(employee);
    }
    using Clock = std::chrono::steady_clock;
    auto start = Clock::now();
    auto sequential = aboveAverage(employees.get(), count, 1, false);
    auto middle = Clock::now();
    auto parallel = aboveAverage(employees.get(), count, workers, true);
    auto stop = Clock::now();
    double seq = std::chrono::duration<double, std::milli>(middle - start).count();
    double par = std::chrono::duration<double, std::milli>(stop - middle).count();
    std::cout << "Sequential: " << seq << " ms\nParallel: " << par << " ms\n";
    if (par > 0) std::cout << "Speedup: " << seq / par << "x\n";
    std::cout << "Results match: " << (([&] { if (sequential.count != parallel.count) return false; for (std::size_t i = 0; i < sequential.count; ++i) if (sequential.values[i] != parallel.values[i]) return false; return true; }() ? "yes" : "no"))
              << "\nAbove department average: " << parallel.count << "\n";
    int show;
    std::cout << "Print matching employees? (1 yes, 0 no)\n> ";
    if (std::cin >> show && show == 1) {
        for (std::size_t j = 0; j < parallel.count; ++j) {
            const auto& e = employees[parallel.values[j]];
            std::cout << e.name << " | " << e.position << " | " << e.department << " | " << e.salary << '\n';
        }
    }
}
