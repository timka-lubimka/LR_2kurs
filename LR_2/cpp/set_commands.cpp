#include "set_commands.h"
#include "myset.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
void set_commands(const std::string &file, const std::string &query, std::ostream &output) {
    MySet set;
    std::ifstream input(file);
    if (input) {
        std::string value;
        while (input >> value) {
            SETADD(set, value);
        }
    } else {
        std::ofstream create(file);
        if (!create) {
            throw std::runtime_error("Cannot create data file");
        }
    }
    std::istringstream command(query);
    std::string operation, key, extra;
    command >> operation >> key;
    if (key.empty() || (command >> extra)) {
        throw std::runtime_error("Query: SETADD/SETDEL/SET_AT value");
    }
    if (operation == "SETADD") {
        output << (SETADD(set, key) ? "ADDED" : "EXISTS") << '\n';
    } else if (operation == "SETDEL") {
        output << (SETDEL(set, key) ? "DELETED" : "NOT FOUND") << '\n';
    } else if (operation == "SET_AT") {
        output << (SET_AT(set, key) ? "YES" : "NO") << '\n';
        return;
    } else {
        throw std::runtime_error("Unknown set operation");
    }
    std::ofstream save(file, std::ios::trunc);
    if (!save) {
        throw std::runtime_error("Cannot save file");
    }

    SetSave(set, save);
}
