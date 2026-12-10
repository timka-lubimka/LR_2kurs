#include "race_screen.h"
#include "race_shared.h"
#include "terminal_input.h"

#include <iostream>
#include <string>

namespace {
int number(const char* text) {
    try {
        std::size_t used = 0;
        const int result = std::stoi(text, &used);
        return used == std::string(text).size() ? result : -1;
    } catch (...) { return -1; }
}
}

int main(int argc, char* argv[]) {
    const int lanes = argc > 1 ? number(argv[1]) : 4;
    const int distance = argc > 2 ? number(argv[2]) : 30;
    if (argc > 3 || lanes < 1 || lanes > race::maxHorses ||
        distance < race::minDistance || distance > race::maxDistance) {
        std::cerr << "Usage: Organizer [lanes 1..8] [distance 10..55]\n";
        return 1;
    }
    if (!race_create(lanes, distance)) {
        std::cerr << "Cannot create race (another organizer may be running).\n";
        return 1;
    }

    race::State state{};
    while (race_read(&state)) {
        race_remove_exited();
        if (!race_read(&state)) break;
        if (state.phase == race::Phase::Waiting && state.connections == lanes)
            race_start();

        const auto command = readCommand();
        if (command == Command::Start) race_start();
        if (command == Command::Stop) race_stop();

        if (!race_read(&state)) break;
        showRace(state, race_now_ms());
        if (state.phase == race::Phase::Finished || state.phase == race::Phase::Stopped) {
            race_stop();
            break;
        }
        race_wait_finish(100);
    }

    while (race_read(&state) && state.connections > 0) {
        race_remove_exited();
        race_wait_finish(100);
    }
    if (race_read(&state)) {
        showRace(state, race_now_ms());
        std::cout << "All horse processes have finished.\n";
    }
    race_close();
}
