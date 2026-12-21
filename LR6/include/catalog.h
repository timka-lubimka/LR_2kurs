#pragma once
#include "db.h"
#include <string>

Id add_customer(Database& db, const string& name, const string& phone, const string& address);
Id add_restaurant(Database& db, const string& name, const string& address);
Id add_dish(Database& db, Id restaurant_id, const string& name, const string& price);
Id add_courier(Database& db, const string& name, const string& phone);
void show_dishes(Database& db, Id restaurant_id);
