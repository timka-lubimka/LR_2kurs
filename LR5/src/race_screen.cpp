#include "race_screen.h"
#include "race_shared.h"

#include <iomanip>
#include <iostream>
#include <string>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace {
const char* phaseName(race::Phase phase) {
    switch (phase) {
        case race::Phase::Waiting: return "Waiting";
        case race::Phase::Running: return "Running";
        case race::Phase::Finished: return "Finished";
        case race::Phase::Stopped: return "Stopped";
    }
    return "Unknown";
}

void enableAnsi() {
#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(console, &mode))
        SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}
}

void showRace(const race::State& state, std::uint64_t nowMs) {
    if (!race_lock_console()) return;
    static bool configured = false;
    if (!configured) { enableAnsi(); configured = true; }

    std::cout << "\033[2J\033[H";
    std::cout << "LAB 5 - HORSE RACE  |  " << phaseName(state.phase) << '\n';
    std::cout << "Horses: " << state.connections << '/' << state.lanes << " | Time: ";
    const double seconds = state.startedAt
        ? (nowMs - state.startedAt) / 1000.0 : 0.0;
    std::cout << std::fixed << std::setprecision(1) << seconds << " s\n";
#ifdef _WIN32
    std::cout << "Enter = start early,  Q = stop\n\n";
#else
    std::cout << "Enter = start early,  q + Enter = stop\n\n";
#endif

    for (int lane = 0; lane < state.lanes; ++lane)
        std::cout << race::laneText(state, lane) << '\n';
    if (state.phase == race::Phase::Stopped) std::cout << "\nRace cancelled.\n";
    if (state.phase == race::Phase::Finished)
        std::cout << "\nWinner: horse " << state.winner + 1 << "\n";
    std::cout << std::flush;
    race_unlock_console();
}
