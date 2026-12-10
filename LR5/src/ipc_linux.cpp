#ifndef _WIN32
#include "ipc.h"

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <new>
#include <ctime>
#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

namespace {
constexpr char filename[] = "race_state.bin";
constexpr std::uint32_t magic = 0x4C523532;

struct Block {
    pthread_mutex_t dataMutex;
    pthread_mutex_t consoleMutex;
    sem_t slots;
    sem_t start;
    sem_t finish;
    sem_t stop;
    race::State state;
    std::uint32_t ready;
};

Block* block = nullptr;
int fd = -1;
bool owner = false;
bool initialized = false;

bool timedTake(sem_t* semaphore, int milliseconds) {
    if (milliseconds <= 0) return sem_trywait(semaphore) == 0;
    timespec time{};
    clock_gettime(CLOCK_REALTIME, &time);
    time.tv_sec += milliseconds / 1000;
    time.tv_nsec += (milliseconds % 1000) * 1000000L;
    if (time.tv_nsec >= 1000000000L) {
        ++time.tv_sec;
        time.tv_nsec -= 1000000000L;
    }
    int result;
    do { result = sem_timedwait(semaphore, &time); } while (result == -1 && errno == EINTR);
    return result == 0;
}

void signal(sem_t* semaphore, int count) {
    for (int i = 0; i < count; ++i) sem_post(semaphore);
}

bool mapFile() {
    void* memory = mmap(nullptr, sizeof(Block), PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (memory == MAP_FAILED) return false;
    block = static_cast<Block*>(memory);
    return true;
}
}

namespace ipc {
bool create(int lanes, int distance) {
    close();
    fd = open(filename, O_RDWR | O_CREAT, 0600);
    if (fd == -1) return false;
    if (flock(fd, LOCK_EX | LOCK_NB) == -1 ||
        ftruncate(fd, sizeof(Block)) == -1 || !mapFile()) {
        close();
        return false;
    }
    owner = true;
    ::new (static_cast<void*>(block)) Block{};
    pthread_mutexattr_t attributes;
    if (pthread_mutexattr_init(&attributes) != 0) { close(); return false; }
    pthread_mutexattr_setpshared(&attributes, PTHREAD_PROCESS_SHARED);
    pthread_mutexattr_setrobust(&attributes, PTHREAD_MUTEX_ROBUST);
    const bool ok = pthread_mutex_init(&block->dataMutex, &attributes) == 0 &&
                    pthread_mutex_init(&block->consoleMutex, &attributes) == 0;
    pthread_mutexattr_destroy(&attributes);
    if (!ok || sem_init(&block->slots, 1, lanes) != 0 ||
        sem_init(&block->start, 1, 0) != 0 ||
        sem_init(&block->finish, 1, 0) != 0 ||
        sem_init(&block->stop, 1, 0) != 0) {
        close();
        return false;
    }
    if (!race::initialize(block->state, lanes, distance, pid())) {
        close();
        return false;
    }
    const char* terminal = ttyname(STDOUT_FILENO);
    if (terminal) {
        std::strncpy(block->state.consolePath, terminal,
                     sizeof(block->state.consolePath) - 1);
    }
    initialized = true;
    __atomic_store_n(&block->ready, magic, __ATOMIC_RELEASE);
    return true;
}

bool connect() {
    close();
    fd = open(filename, O_RDWR);
    if (fd == -1 || !mapFile()) { close(); return false; }
    if (__atomic_load_n(&block->ready, __ATOMIC_ACQUIRE) != magic ||
        block->state.organizerPid == 0) {
        close();
        return false;
    }
    return true;
}

void close() {
    const bool created = owner;
    if (block && owner && initialized) {
        __atomic_store_n(&block->ready, 0U, __ATOMIC_RELEASE);
        sem_destroy(&block->slots);
        sem_destroy(&block->start);
        sem_destroy(&block->finish);
        sem_destroy(&block->stop);
        pthread_mutex_destroy(&block->dataMutex);
        pthread_mutex_destroy(&block->consoleMutex);
    }
    if (block) munmap(block, sizeof(Block));
    block = nullptr;
    if (fd != -1) ::close(fd);
    fd = -1;
    owner = false;
    initialized = false;
    if (created) unlink(filename);
}

race::State* state() { return block ? &block->state : nullptr; }
bool lock(pthread_mutex_t* mutex) {
    const int result = pthread_mutex_lock(mutex);
#ifdef EOWNERDEAD
    if (result == EOWNERDEAD) {
        pthread_mutex_consistent(mutex);
        return true;
    }
#endif
    return result == 0;
}
bool lockData() { return block && lock(&block->dataMutex); }
void unlockData() { if (block) pthread_mutex_unlock(&block->dataMutex); }
bool lockConsole() { return block && lock(&block->consoleMutex); }
void unlockConsole() { if (block) pthread_mutex_unlock(&block->consoleMutex); }
bool takeSlot() { return block && sem_trywait(&block->slots) == 0; }
void freeSlot() { if (block) sem_post(&block->slots); }
void signalStart(int count) { if (block) signal(&block->start, count); }
bool waitStart() { return block && timedTake(&block->start, 200); }
void signalFinish() { if (block) sem_post(&block->finish); }
bool waitFinish(int ms) { return block && timedTake(&block->finish, ms); }
void signalStop(int count) { if (block) signal(&block->stop, count); }
bool waitStop(int ms) { return block && timedTake(&block->stop, ms); }
std::uint32_t pid() { return static_cast<std::uint32_t>(getpid()); }
std::uint64_t nowMs() {
    timespec now{};
    clock_gettime(CLOCK_MONOTONIC, &now);
    return static_cast<std::uint64_t>(now.tv_sec) * 1000 + now.tv_nsec / 1000000;
}
bool processExited(std::uint32_t id) {
    if (id == 0) return true;
    if (kill(static_cast<pid_t>(id), 0) == -1 && errno == ESRCH) return true;
    std::ifstream status("/proc/" + std::to_string(id) + "/stat");
    std::string line;
    if (std::getline(status, line)) {
        const auto end = line.rfind(')');
        if (end != std::string::npos && line.size() > end + 2)
            return line[end + 2] == 'Z' || line[end + 2] == 'X';
    }
    return false;
}
void drawLane(const race::State& state, int lane) {
    if (!state.consolePath[0]) return;
    const int terminal = open(state.consolePath, O_WRONLY | O_NOCTTY);
    if (terminal == -1) return;
    const std::string text = "\033[s\033[" + std::to_string(5 + lane) +
        ";1H\033[2K" + race::laneText(state, lane) + "\033[u";
    write(terminal, text.data(), text.size());
    ::close(terminal);
}
}
#endif
