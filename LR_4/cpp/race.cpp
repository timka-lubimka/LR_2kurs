#include "lab.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <barrier>
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <latch>
#include <syncstream>
#include <mutex>
#include <random>
#include <semaphore>
#include <thread>
#include <memory>

namespace {
using Clock = std::chrono::steady_clock;
constexpr std::array names{"Mutex", "Semaphore", "Barrier", "SpinLock", "SpinWait", "Monitor"};

struct Runner {
    char symbol;
    int position = 0;
    Clock::duration time{};
};

class Monitor {
    std::mutex mutex;
    std::condition_variable changed;
    bool busy = false;

public:
    void enter() {
        std::unique_lock lock(mutex);
        changed.wait(lock, [this] { return !busy; });
        busy = true;
    }

    void leave() {
        {
            std::lock_guard lock(mutex);
            busy = false;
        }
        changed.notify_one();
    }
};

double race(int mode, int distance, const char* symbols, int count, bool show) {
    auto runners = std::make_unique<Runner[]>(count);
    for (int i = 0; i < count; ++i) runners[i].symbol = symbols[i];
    std::barrier start(count + 1);
    std::latch spinReady(count);
    std::barrier round(count);
    std::mutex mutex;
    std::binary_semaphore semaphore(1);
    std::atomic_flag spin = ATOMIC_FLAG_INIT;
    std::atomic<bool> go{false};
    Monitor monitor;
    auto workers = std::make_unique<std::jthread[]>(count);
    Clock::time_point started;
    for (int i = 0; i < count; ++i) {
        workers[i] = std::jthread([&, i] {
            if (mode == 4) {
                spinReady.count_down();
                while (!go.load(std::memory_order_acquire)) std::this_thread::yield();
            } else {
                start.arrive_and_wait();
            }
            auto& runner = runners[i];
            for (int step = 0; step < distance; ++step) {
                switch (mode) {
                case 0:
                    { std::lock_guard lock(mutex); ++runner.position; }
                    break;
                case 1:
                    semaphore.acquire();
                    ++runner.position;
                    semaphore.release();
                    break;
                case 2:
                    ++runner.position;
                    round.arrive_and_wait();
                    break;
                case 3:
                    while (spin.test_and_set(std::memory_order_acquire)) std::this_thread::yield();
                    ++runner.position;
                    spin.clear(std::memory_order_release);
                    break;
                case 4:
                    ++runner.position;
                    break;
                case 5:
                    monitor.enter();
                    ++runner.position;
                    monitor.leave();
                    break;
                }
                if (show) {
                    if (runner.position % std::max(1, distance / 4) == 0 || runner.position == distance) {
                        std::osyncstream(std::cout) << "Thread " << i + 1 << " "
                            << std::string(runner.position, runner.symbol) << '\n';
                    }
                    std::this_thread::sleep_for(std::chrono::milliseconds(1 + i % 3));
                }
            }
            runner.time = Clock::now() - started;
        });
    }
    if (mode == 4) spinReady.wait();
    started = Clock::now();
    if (mode == 4) go.store(true, std::memory_order_release);
    else start.arrive_and_wait();
    for (int i = 0; i < count; ++i) workers[i].join();
    double ms = std::chrono::duration<double, std::milli>(Clock::now() - started).count();
    if (show) {
        auto order = std::make_unique<int[]>(count);
        for (int i = 0; i < count; ++i) order[i] = i;
        std::stable_sort(order.get(), order.get() + count, [&](int a, int b) {
            return runners[a].time < runners[b].time;
        });
        int place = 0;
        for (int placeIndex = 0; placeIndex < count; ++placeIndex) {
            int i = order[placeIndex];
            const auto& runner = runners[i];
            std::cout << ++place << ". Thread " << i + 1 << " "
                      << std::string(runner.position, runner.symbol) << " "
                      << std::chrono::duration<double, std::milli>(runner.time).count() << " ms\n";
        }
    }
    return ms;
}
}

void runRace() {
    int count, distance, mode;
    std::cout << "Threads (1..64), distance (1..100000), mode (1..6; 0 = benchmark all)\n"
              << "1 Mutex | 2 Semaphore | 3 Barrier | 4 SpinLock | 5 SpinWait | 6 Monitor\n> ";
    if (!(std::cin >> count >> distance >> mode)) return;
    if (count < 1 || count > 64 || distance < 1 || distance > 100000 || mode < 0 || mode > 6) {
        std::cout << "Invalid parameters\n";
        return;
    }
    std::mt19937 random(std::random_device{}());
    std::uniform_int_distribution<int> ascii(33, 126);
    auto symbols = std::make_unique<char[]>(count);
    for (int i = 0; i < count; ++i) symbols[i] = static_cast<char>(ascii(random));
    if (mode != 0) {
        if (distance > 200) {
            std::cout << "For the demonstration use a distance of at most 200\n";
            return;
        }
        double ms = race(mode - 1, distance, symbols.get(), count, true);
        std::cout << names[mode - 1] << ": " << ms << " ms\n";
        return;
    }
    for (int i = 0; i < 6; ++i) {
        race(i, distance, symbols.get(), count, false);
        std::array<double, 5> times;
        for (double& time : times) time = race(i, distance, symbols.get(), count, false);
        std::sort(times.begin(), times.end());
        std::cout << names[i] << ": " << times[2] << " ms (median of 5)\n";
    }
    std::cout << "Barrier synchronizes every step; SpinWait handles the start only.\n";
}
