#pragma once

#include <cstdint>
#include <string>

namespace race {

constexpr int maxHorses = 8;
constexpr int minDistance = 10;
constexpr int maxDistance = 55;

enum class Phase : std::int32_t { Waiting, Running, Finished, Stopped };

struct State {
    std::uint32_t organizerPid = 0;
    char consolePath[128]{};
    int connections = 0;
    int lanes = 0;
    int distance = 0;
    Phase phase = Phase::Waiting;
    int winner = -1;
    std::uint64_t startedAt = 0;
    std::uint32_t horsePid[maxHorses]{};
    int position[maxHorses]{};
};

struct StepResult {
    bool moved = false;
    bool winner = false;
    int position = -1;
};

bool initialize(State& state, int lanes, int distance, std::uint32_t organizerPid);
int join(State& state, std::uint32_t horsePid);
bool leave(State& state, int lane, std::uint32_t horsePid);
bool start(State& state, std::uint64_t time);
StepResult step(State& state, int lane, std::uint32_t horsePid);
bool stop(State& state);
std::string laneText(const State& state, int lane);

}
