#include "terminal_input.h"

#ifdef _WIN32
#include <conio.h>
Command readCommand() {
    if (!_kbhit()) return Command::None;
    const int key = _getch();
    if (key == '\r' || key == '\n') return Command::Start;
    if (key == 'q' || key == 'Q') return Command::Stop;
    return Command::None;
}
#else
#include <poll.h>
#include <unistd.h>
#include <iostream>
#include <string>
Command readCommand() {
    pollfd input{STDIN_FILENO, POLLIN, 0};
    if (poll(&input, 1, 0) <= 0 || !(input.revents & POLLIN))
        return Command::None;
    std::string line;
    if (!std::getline(std::cin, line)) return Command::None;
    if (line.empty()) return Command::Start;
    if (line == "q" || line == "Q") return Command::Stop;
    return Command::None;
}
#endif
