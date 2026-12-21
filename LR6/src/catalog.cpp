#include "catalog.h"
#include <iostream>

using namespace std;
static Id inserted_id(PGresult* result) {
    Id id = stoll(value(result, 0, 0));
    PQclear(result);
    return id;
}

Id add_customer(Database& db, const string& name, const string& phone, const string& address) {
    return inserted_id(db.query("INSERT INTO customers(name,phone,address) VALUES($1,$2,$3) RETURNING id", {name, phone, address}));
}
Id add_restaurant(Database& db, const string& name, const string& address) {
    return inserted_id(db.query("INSERT INTO restaurants(name,address) VALUES($1,$2) RETURNING id", {name, address}));
}
Id add_dish(Database& db, Id restaurant_id, const string& name, const string& price) {
    return inserted_id(db.query("INSERT INTO dishes(restaurant_id,name,price) VALUES($1,$2,$3) RETURNING id",
                                {to_string(restaurant_id), name, price}));
}
Id add_courier(Database& db, const string& name, const string& phone) {
    return inserted_id(db.query("INSERT INTO couriers(name,phone) VALUES($1,$2) RETURNING id", {name, phone}));
}
void show_dishes(Database& db, Id restaurant_id) {
    PGresult* result = db.query("SELECT id,name,price FROM dishes WHERE restaurant_id=$1 AND available=TRUE ORDER BY name",
                                {to_string(restaurant_id)});
    for (int i = 0; i < PQntuples(result); ++i)
        cout << value(result,i,0) << " | " << value(result,i,1) << " | " << value(result,i,2) << " руб.\n";
    PQclear(result);
}
