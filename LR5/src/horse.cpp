#include "race_shared.h"

#include <iostream>
#include <random>

class Runner {
public:
    virtual ~Runner() = default;
    virtual int delayMs() = 0;
};

class RandomRunner final : public Runner {
public:
    RandomRunner() : generator_(std::random_device{}()), delay_(70, 230) {}
    int delayMs() override { return delay_(generator_); }
private:
    std::mt19937 generator_;
    std::uniform_int_distribution<int> delay_;
};

void run(Runner& runner, int lane) {
    race_draw_lane(lane);
    if (!race_wait_start()) return;
    while (race_organizer_alive() && !race_wait_stop(runner.delayMs())) {
        bool won = false;
        if (!race_step(lane, &won) || won) break;
    }
}

int main() {
    if (!race_connect()) {
        std::cerr << "No organizer found. Start Organizer first.\n";
        return 1;
    }
    const int lane = race_join();
    if (lane < 0) {
        std::cerr << "The race is full or has already started.\n";
        race_close();
        return 1;
    }
    std::cout << "Horse joined lane " << lane + 1 << "\n" << std::flush;
    RandomRunner horse;
    run(horse, lane);
    race_leave(lane);
    race_close();
}
