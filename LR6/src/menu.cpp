#include "menu.h"
#include "catalog.h"
#include "orders.h"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace std;
static string input(const string& prompt) {
    cout << prompt;
    string text;
    getline(cin, text);
    if (!cin) throw runtime_error("Ошибка ввода");
    return text;
}

static Id number(const string& prompt) {
    string text = input(prompt);
    size_t pos = 0;
    Id result = stoll(text, &pos);
    if (pos != text.size() || result <= 0) throw runtime_error("Введите положительное целое число");
    return result;
}

void run_menu(Database& db) {
    while (true) {
        cout << "\n1 Клиент  2 Ресторан  3 Блюдо  4 Курьер  5 Меню ресторана\n"
                  << "6 Новый заказ  7 Назначить курьера  8 Статус заказа\n"
                  << "9 Список заказов  10 Отчёт  11 Состав заказа  0 Выход\n";
        try {
            string choice = input("Выбор: ");
            if (choice == "0") return;
            if (choice == "1") {
                string name=input("Имя: ");
                string phone=input("Телефон: ");
                string address=input("Адрес: ");
                cout << "ID: " << add_customer(db,name,phone,address) << '\n';
            } else if (choice == "2") {
                string name=input("Название: ");
                string address=input("Адрес: ");
                cout << "ID: " << add_restaurant(db,name,address) << '\n';
            } else if (choice == "3") {
                Id id=number("ID ресторана: ");
                string name=input("Название: ");
                string price=input("Цена: ");
                cout << "ID: " << add_dish(db,id,name,price) << '\n';
            } else if (choice == "4") {
                string name=input("Имя: ");
                string phone=input("Телефон: ");
                cout << "ID: " << add_courier(db,name,phone) << '\n';
            } else if (choice == "5") {
                show_dishes(db,number("ID ресторана: "));
            } else if (choice == "6") {
                Id customer=number("ID клиента: "), restaurant=number("ID ресторана: ");
                Id count=number("Сколько разных блюд: ");
                vector<pair<Id,int>> items;
                for (Id i=0;i<count;++i) {
                    Id dish=number("ID блюда: "), qty=number("Количество: ");
                    if (qty > numeric_limits<int>::max()) throw runtime_error("Слишком большое количество");
                    items.push_back({dish,static_cast<int>(qty)});
                }
                cout << "Заказ создан, ID: " << create_order(db,customer,restaurant,items) << '\n';
            } else if (choice == "7") {
                Id order=number("ID заказа: "), courier=number("ID курьера: ");
                assign_courier(db,order,courier);
                cout << "Курьер назначен\n";
            } else if (choice == "8") {
                Id order=number("ID заказа: ");
                change_status(db,order,input("Новый статус (cooking/on_the_way/delivered/cancelled): "));
                cout << "Статус изменён\n";
            } else if (choice == "9") {
                show_orders(db,input("Фильтр по статусу (пусто = все): "));
            } else if (choice == "10") {
                show_restaurant_report(db);
            } else if (choice == "11") {
                show_order_items(db,number("ID заказа: "));
            } else {
                cout << "Нет такого пункта\n";
            }
        } catch (const exception& error) {
            cout << "Ошибка: " << error.what() << '\n';
            if (!cin) return;
        }
    }
}
