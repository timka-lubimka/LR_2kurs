#pragma once

#include "race_model.h"

#ifdef _WIN32
#  ifdef RACE_SHARED_BUILD
#    define RACE_API __declspec(dllexport)
#  else
#    define RACE_API __declspec(dllimport)
#  endif
#else
#  define RACE_API
#endif

extern "C" {
RACE_API bool race_create(int lanes, int distance);
RACE_API bool race_connect();
RACE_API void race_close();

RACE_API bool race_read(race::State* result);
RACE_API bool race_write(const race::State* state);
RACE_API bool race_lock_data();
RACE_API void race_unlock_data();
RACE_API bool race_read_unlocked(race::State* result);
RACE_API bool race_write_unlocked(const race::State* state);
RACE_API bool race_lock_console();
RACE_API void race_unlock_console();

RACE_API void race_draw_lane(int lane);
RACE_API bool race_organizer_alive();
RACE_API int race_join();
RACE_API bool race_leave(int lane);
RACE_API bool race_start();
RACE_API bool race_step(int lane, bool* winner);
RACE_API bool race_stop();
RACE_API void race_remove_exited();

RACE_API bool race_wait_start();
RACE_API bool race_wait_stop(int ms);
RACE_API bool race_wait_finish(int ms);
RACE_API std::uint64_t race_now_ms();
}
