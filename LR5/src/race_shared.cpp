#include "race_shared.h"
#include "ipc.h"

namespace {

class DataLock {
public:
    DataLock() : locked_(ipc::lockData()) {}
    ~DataLock() { if (locked_) ipc::unlockData(); }
    explicit operator bool() const { return locked_; }
private:
    bool locked_;
};
}

extern "C" {
bool race_create(int lanes, int distance) {
    if (lanes < 1 || lanes > race::maxHorses ||
        distance < race::minDistance || distance > race::maxDistance ||
        !ipc::create(lanes, distance)) return false;
    return true;
}

bool race_connect() { return ipc::connect(); }
void race_close() { ipc::close(); }

bool race_lock_data() { return ipc::lockData(); }
void race_unlock_data() { ipc::unlockData(); }
bool race_lock_console() { return ipc::lockConsole(); }
void race_unlock_console() { ipc::unlockConsole(); }

bool race_read_unlocked(race::State* result) {
    if (!result || !ipc::state()) return false;
    *result = *ipc::state();
    return true;
}

bool race_read(race::State* result) {
    DataLock guard;
    return guard && race_read_unlocked(result);
}

bool race_write_unlocked(const race::State* state) {
    if (!state || !ipc::state()) return false;
    // Only the organizer can write the entire structure.
    // Normal racing updates must use race_join / race_step / race_leave.
    if (ipc::pid() != ipc::state()->organizerPid) return false;
    *ipc::state() = *state;
    return true;
}

bool race_write(const race::State* state) {
    DataLock guard;
    return guard && race_write_unlocked(state);
}

void race_draw_lane(int lane) {
    race::State snapshot{};
    if (!race_read(&snapshot) || lane < 0 || lane >= snapshot.lanes) return;
    if (!ipc::lockConsole()) return;
    ipc::drawLane(snapshot, lane);
    ipc::unlockConsole();
}

bool race_organizer_alive() {
    race::State snapshot{};
    return race_read(&snapshot) && !ipc::processExited(snapshot.organizerPid);
}

int race_join() {

    if (!ipc::takeSlot()) return -1;
    int lane = -1;
    {
        DataLock guard;
        if (guard) lane = race::join(*ipc::state(), ipc::pid());
    }
    if (lane == -1) ipc::freeSlot();
    return lane;
}

bool race_leave(int lane) {
    bool left = false;
    {
        DataLock guard;
        if (guard) left = race::leave(*ipc::state(), lane, ipc::pid());
    }
    if (left) ipc::freeSlot();
    return left;
}

bool race_start() {
    int horses = 0;
    {
        DataLock guard;
        if (!guard || ipc::pid() != ipc::state()->organizerPid ||
            !race::start(*ipc::state(), ipc::nowMs())) return false;
        horses = ipc::state()->connections;
    }
    ipc::signalStart(horses);
    return true;
}

bool race_step(int lane, bool* winner) {
    if (!winner) return false;
    race::StepResult result;
    {
        DataLock guard;
        if (!guard) return false;
        result = race::step(*ipc::state(), lane, ipc::pid());
    }
    *winner = result.winner;
    if (result.moved) race_draw_lane(lane);
    if (result.winner) ipc::signalFinish();
    return result.moved;
}

bool race_stop() {
    int horses = 0;
    bool changed = false;
    {
        DataLock guard;
        if (!guard || ipc::pid() != ipc::state()->organizerPid) return false;
        changed = race::stop(*ipc::state());
        horses = ipc::state()->connections;
    }
    ipc::signalStop(horses);       
    ipc::signalStart(horses);      
    return changed;
}

bool race_wait_start() {

    while (race_organizer_alive()) {
        if (ipc::waitStart()) {
            race::State snapshot{};
            return race_read(&snapshot) && snapshot.phase == race::Phase::Running;
        }
        race::State snapshot{};
        if (!race_read(&snapshot) || snapshot.phase == race::Phase::Stopped ||
            snapshot.phase == race::Phase::Finished) return false;
    }
    return false;
}

bool race_wait_stop(int ms) { return ipc::waitStop(ms); }
bool race_wait_finish(int ms) { return ipc::waitFinish(ms); }
std::uint64_t race_now_ms() { return ipc::nowMs(); }

void race_remove_exited() {
    race::State snapshot{};
    if (!race_read(&snapshot) || ipc::pid() != snapshot.organizerPid) return;
    for (int lane = 0; lane < snapshot.lanes; ++lane) {
        const auto horsePid = snapshot.horsePid[lane];
        if (!horsePid || !ipc::processExited(horsePid)) continue;
        bool removed = false;
        {
            DataLock guard;
            if (guard) removed = race::leave(*ipc::state(), lane, horsePid);
        }
        if (removed) ipc::freeSlot();
    }
}
} 
