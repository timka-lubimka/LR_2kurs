@echo off
setlocal
cd /d "%~dp0"
if not exist bin mkdir bin
set SRC=cpp\include\array.cpp cpp\include\singly_list.cpp cpp\include\doubly_list.cpp cpp\include\stack.cpp cpp\include\queue.cpp cpp\include\hash_table.cpp cpp\include\complete_tree.cpp cpp\include\bst.cpp cpp\include\serialization.cpp
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Icpp/include cpp/main.cpp %SRC% -o bin/lr3-cpp.exe || exit /b 1
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Icpp/include cpp/benchmark.cpp %SRC% -o bin/benchmark-cpp.exe || exit /b 1
echo OK: bin\lr3-cpp.exe
