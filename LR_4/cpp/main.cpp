#include "lab.h"
#include <iostream>

int main() {
    int choice;
    while (std::cout << "\nLR4 / variant 19\n1. Race\n2. Employees\n3. Banker\n0. Exit\n> ",
           std::cin >> choice && choice != 0) {
        switch (choice) {
        case 1: runRace(); break;
        case 2: runEmployees(); break;
        case 3: runBanker(); break;
        default: std::cout << "Unknown option\n";
        }
    }
}
