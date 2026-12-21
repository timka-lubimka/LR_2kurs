#include "db.h"
#include "menu.h"
#include <cstdlib>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;
int main() {
    #ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    const char* url = getenv("DATABASE_URL");
    if (!url) {
        cerr << "Укажите DATABASE_URL для подключения к PostgreSQL\n";
        return 1;
    }
    try {
        Database db(url);
        run_menu(db);
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
