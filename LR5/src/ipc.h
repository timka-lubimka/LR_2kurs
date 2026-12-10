#pragma once

#include "race_model.h"

#include <cstdint>

namespace ipc {
bool create(int lanes, int distance);
bool connect();
void close();
race::State* state();

bool lockData();
void unlockData();
bool lockConsole();
void unlockConsole();

bool takeSlot();
void freeSlot();
void signalStart(int count);
bool waitStart();
void signalFinish();
bool waitFinish(int ms);
void signalStop(int count);
bool waitStop(int ms);

std::uint32_t pid();
std::uint64_t nowMs();
bool processExited(std::uint32_t processId);
void drawLane(const race::State& state, int lane);
}
