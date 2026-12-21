#pragma once
#include "db.h"
#include <utility>
#include <vector>

using std::pair;

Id create_order(Database& db, Id customer_id, Id restaurant_id,
                  const vector<pair<Id,int>>& items);
void assign_courier(Database& db, Id order_id, Id courier_id);
void change_status(Database& db, Id order_id, const string& new_status);
void show_orders(Database& db, const string& status);
void show_order_items(Database& db, Id order_id);
void show_restaurant_report(Database& db);
