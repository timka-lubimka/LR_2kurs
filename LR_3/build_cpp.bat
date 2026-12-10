@echo off
setlocal
cd /d "%~dp0"
if not exist bin mkdir bin
set SRC=cpp\src\array.cpp cpp\src\singly_list.cpp cpp\src\doubly_list.cpp cpp\src\stack.cpp cpp\src\queue.cpp cpp\src\hash_table.cpp cpp\src\complete_tree.cpp cpp\src\bst.cpp cpp\src\serialization.cpp
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Icpp/include cpp/main.cpp %SRC% -o bin/lr3-cpp.exe || exit /b 1
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Icpp/include cpp/benchmark.cpp %SRC% -o bin/benchmark-cpp.exe || exit /b 1
echo OK: bin\lr3-cpp.exe
