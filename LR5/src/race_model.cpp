#include "race_model.h"

#include <string>

namespace race {

bool initialize(State& state, int lanes, int distance, std::uint32_t pid) {
    if (lanes < 1 || lanes > maxHorses ||
        distance < minDistance || distance > maxDistance || pid == 0) {
        return false;
    }
    state = {};
    state.organizerPid = pid;
    state.lanes = lanes;
    state.distance = distance;
    return true;
}

int join(State& state, std::uint32_t pid) {
    if (pid == 0 || state.phase != Phase::Waiting) return -1;

    for (int lane = 0; lane < state.lanes; ++lane) {
        if (state.horsePid[lane] == pid) return -1;
    }
    for (int lane = 0; lane < state.lanes; ++lane) {
        if (state.horsePid[lane] == 0) {
            state.horsePid[lane] = pid;
            state.position[lane] = 0;
            ++state.connections;
            return lane;
        }
    }
    return -1;
}

bool leave(State& state, int lane, std::uint32_t pid) {
    if (lane < 0 || lane >= state.lanes || pid == 0 || state.horsePid[lane] != pid) {
        return false;
    }
    state.horsePid[lane] = 0;
    --state.connections;
    return true;
}

bool start(State& state, std::uint64_t time) {
    if (state.phase != Phase::Waiting || state.connections == 0) return false;
    state.phase = Phase::Running;
    state.startedAt = time;
    return true;
}

StepResult step(State& state, int lane, std::uint32_t pid) {
    if (state.phase != Phase::Running || lane < 0 || lane >= state.lanes ||
        pid == 0 || state.horsePid[lane] != pid) return {};

    const int position = ++state.position[lane];
    const bool won = position == state.distance;
    if (won) {
        state.winner = lane;
        state.phase = Phase::Finished;
    }
    return {true, won, position};
}

bool stop(State& state) {
    if (state.phase != Phase::Waiting && state.phase != Phase::Running) return false;
    state.phase = Phase::Stopped;
    return true;
}

std::string laneText(const State& state, int lane) {
    if (lane < 0 || lane >= state.lanes) return {};
    std::string track(state.distance, '.');
    if (state.horsePid[lane]) {
        const int position = state.position[lane];
        track[position < state.distance ? position : state.distance - 1] = 'H';
    }
    std::string result = "Lane " + std::to_string(lane + 1) + " [" + track + "]";
    if (state.horsePid[lane])
        result += " PID=" + std::to_string(state.horsePid[lane]);
    if (state.winner == lane) result += "  WINNER!";
    return result;
}

}
