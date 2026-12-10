#ifdef _WIN32
#include "ipc.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string>

namespace {
constexpr wchar_t guardName[] = L"Local\\LR5Race2_Organizer";
constexpr wchar_t memoryName[] = L"Local\\LR5Race2_Memory";
constexpr wchar_t dataName[] = L"Local\\LR5Race2_Data";
constexpr wchar_t screenName[] = L"Local\\LR5Race2_Screen";
constexpr wchar_t slotsName[] = L"Local\\LR5Race2_Slots";
constexpr wchar_t startName[] = L"Local\\LR5Race2_Start";
constexpr wchar_t finishName[] = L"Local\\LR5Race2_Finish";
constexpr wchar_t stopName[] = L"Local\\LR5Race2_Stop";

HANDLE guard = nullptr;
HANDLE file = INVALID_HANDLE_VALUE;
HANDLE mapping = nullptr;
HANDLE dataMutex = nullptr;
HANDLE consoleMutex = nullptr;
HANDLE slots = nullptr;
HANDLE start = nullptr;
HANDLE finish = nullptr;
HANDLE stop = nullptr;
race::State* shared = nullptr;

void release(HANDLE& handle) {
    if (handle && handle != INVALID_HANDLE_VALUE) CloseHandle(handle);
    handle = nullptr;
}
bool wait(HANDLE handle, DWORD timeout) {
    if (!handle) return false;
    const DWORD result = WaitForSingleObject(handle, timeout);
    return result == WAIT_OBJECT_0 || result == WAIT_ABANDONED;
}
bool ready() {
    return shared && dataMutex && consoleMutex && slots && start && finish && stop;
}
}

namespace ipc {
bool create(int lanes, int distance) {
    close();
    guard = CreateMutexW(nullptr, TRUE, guardName);
    if (!guard) return false;
    if (GetLastError() == ERROR_ALREADY_EXISTS) { close(); return false; }

    file = CreateFileW(L"race_state.bin", GENERIC_READ | GENERIC_WRITE,
                       FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS,
                       FILE_ATTRIBUTE_NORMAL, nullptr);
    LARGE_INTEGER size{};
    size.QuadPart = sizeof(race::State);
    if (file == INVALID_HANDLE_VALUE ||
        !SetFilePointerEx(file, size, nullptr, FILE_BEGIN) || !SetEndOfFile(file)) {
        close(); return false;
    }
    mapping = CreateFileMappingW(file, nullptr, PAGE_READWRITE, 0,
                                 sizeof(race::State), memoryName);
    if (!mapping) { close(); return false; }
    if (GetLastError() == ERROR_ALREADY_EXISTS) { close(); return false; }
    shared = static_cast<race::State*>(
        MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(race::State)));
    dataMutex = CreateMutexW(nullptr, FALSE, dataName);
    consoleMutex = CreateMutexW(nullptr, FALSE, screenName);
    slots = CreateSemaphoreW(nullptr, lanes, lanes, slotsName);
    start = CreateEventW(nullptr, TRUE, FALSE, startName);
    finish = CreateEventW(nullptr, FALSE, FALSE, finishName);
    stop = CreateEventW(nullptr, TRUE, FALSE, stopName);
    if (!ready() || !race::initialize(*shared, lanes, distance, pid())) {
        close(); return false;
    }
    return true;
}

bool connect() {
    close();
    mapping = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, memoryName);
    if (!mapping) return false;
    shared = static_cast<race::State*>(
        MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(race::State)));
    dataMutex = OpenMutexW(SYNCHRONIZE | MUTEX_MODIFY_STATE, FALSE, dataName);
    consoleMutex = OpenMutexW(SYNCHRONIZE | MUTEX_MODIFY_STATE, FALSE, screenName);
    slots = OpenSemaphoreW(SYNCHRONIZE | SEMAPHORE_MODIFY_STATE, FALSE, slotsName);
    start = OpenEventW(SYNCHRONIZE, FALSE, startName);
    finish = OpenEventW(SYNCHRONIZE | EVENT_MODIFY_STATE, FALSE, finishName);
    stop = OpenEventW(SYNCHRONIZE, FALSE, stopName);
    if (!ready()) { close(); return false; }
    return true;
}

void close() {
    if (shared) UnmapViewOfFile(shared);
    shared = nullptr;
    release(stop); release(finish); release(start); release(slots);
    release(consoleMutex); release(dataMutex); release(mapping);
    if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
    file = INVALID_HANDLE_VALUE;
    if (guard) ReleaseMutex(guard);
    release(guard);
}

race::State* state() { return shared; }
bool lockData() { return wait(dataMutex, INFINITE); }
void unlockData() { if (dataMutex) ReleaseMutex(dataMutex); }
bool lockConsole() { return wait(consoleMutex, INFINITE); }
void unlockConsole() { if (consoleMutex) ReleaseMutex(consoleMutex); }
bool takeSlot() { return wait(slots, 0); }
void freeSlot() { if (slots) ReleaseSemaphore(slots, 1, nullptr); }
void signalStart(int) { if (start) SetEvent(start); }
bool waitStart() {
    if (!start || !stop) return false;
    HANDLE events[] = {stop, start};
    return WaitForMultipleObjects(2, events, FALSE, 200) == WAIT_OBJECT_0 + 1;
}
void signalFinish() { if (finish) SetEvent(finish); }
bool waitFinish(int ms) { return wait(finish, static_cast<DWORD>(ms)); }
void signalStop(int) { if (stop) SetEvent(stop); }
bool waitStop(int ms) { return wait(stop, static_cast<DWORD>(ms)); }
std::uint32_t pid() { return GetCurrentProcessId(); }
std::uint64_t nowMs() { return GetTickCount64(); }
bool processExited(std::uint32_t processId) {
    if (!processId) return true;
    HANDLE process = OpenProcess(SYNCHRONIZE, FALSE, processId);
    if (!process) return GetLastError() == ERROR_INVALID_PARAMETER;
    const bool exited = WaitForSingleObject(process, 0) == WAIT_OBJECT_0;
    CloseHandle(process);
    return exited;
}

void drawLane(const race::State& state, int lane) {
    static bool attached = false;
    if (!attached) {
        FreeConsole();
        attached = AttachConsole(state.organizerPid) != 0;
    }
    if (!attached) return;

    HANDLE console = CreateFileW(L"CONOUT$", GENERIC_READ | GENERIC_WRITE,
                                 FILE_SHARE_READ | FILE_SHARE_WRITE,
                                 nullptr, OPEN_EXISTING, 0, nullptr);
    if (console == INVALID_HANDLE_VALUE) return;

    CONSOLE_SCREEN_BUFFER_INFO info{};
    if (GetConsoleScreenBufferInfo(console, &info)) {
        const COORD original = info.dwCursorPosition;
        const COORD row{0, static_cast<SHORT>(4 + lane)};
        DWORD written = 0;
        if (SetConsoleCursorPosition(console, row)) {
            FillConsoleOutputCharacterA(console, ' ', info.dwSize.X, row, &written);
            SetConsoleCursorPosition(console, row);
            const std::string text = race::laneText(state, lane);
            WriteConsoleA(console, text.c_str(), static_cast<DWORD>(text.size()),
                          &written, nullptr);
            SetConsoleCursorPosition(console, original);
        }
    }
    CloseHandle(console);
}
}
#endif
