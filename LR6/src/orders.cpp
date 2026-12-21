#include "orders.h"
#include <iostream>
#include <set>
#include <stdexcept>

using namespace std;
static bool exists(Database& db, const string& sql, const string& id) {
    PGresult* result = db.query(sql, {id});
    bool found = PQntuples(result) > 0;
    PQclear(result);
    return found;
}

Id create_order(Database& db, Id customer_id, Id restaurant_id,
                  const vector<pair<Id,int>>& items) {
    if (items.empty()) throw runtime_error("Добавьте хотя бы одно блюдо");
    set<Id> used;
    for (const auto& item : items) {
        if (item.second <= 0 || !used.insert(item.first).second)
            throw runtime_error("Количество должно быть положительным, блюда не должны повторяться");
    }
    db.command("BEGIN");
    try {
        if (!exists(db, "SELECT id FROM customers WHERE id=$1", to_string(customer_id)))
            throw runtime_error("Клиент не найден");
        if (!exists(db, "SELECT id FROM restaurants WHERE id=$1", to_string(restaurant_id)))
            throw runtime_error("Ресторан не найден");
        PGresult* order = db.query("INSERT INTO orders(customer_id,restaurant_id) VALUES($1,$2) RETURNING id",
                                    {to_string(customer_id), to_string(restaurant_id)});
        Id order_id = stoll(value(order,0,0));
        PQclear(order);
        for (const auto& item : items) {
            PGresult* dish = db.query("SELECT price FROM dishes WHERE id=$1 AND restaurant_id=$2 AND available=TRUE FOR UPDATE",
                                       {to_string(item.first), to_string(restaurant_id)});
            if (PQntuples(dish) == 0) {
                PQclear(dish);
                throw runtime_error("Блюдо не найдено, недоступно или относится к другому ресторану");
            }
            string price = value(dish,0,0);
            PQclear(dish);
            PGresult* inserted = db.query("INSERT INTO order_items(order_id,dish_id,quantity,price_at_order) VALUES($1,$2,$3,$4)",
                                          {to_string(order_id),to_string(item.first),to_string(item.second),price});
            PQclear(inserted);
        }
        db.command("COMMIT");
        return order_id;
    } catch (...) {
        db.command("ROLLBACK");
        throw;
    }
}

void assign_courier(Database& db, Id order_id, Id courier_id) {
    PGresult* result = db.query("UPDATE orders SET courier_id=$1 WHERE id=$2 AND status IN ('new','cooking') "
                                "AND EXISTS (SELECT 1 FROM couriers WHERE id=$1) RETURNING id",
                                {to_string(courier_id),to_string(order_id)});
    bool ok = PQntuples(result) > 0;
    PQclear(result);
    if (!ok) throw runtime_error("Заказ или курьер не найден либо статус не позволяет назначение");
}

void change_status(Database& db, Id order_id, const string& new_status) {
    PGresult* result = db.query("UPDATE orders SET status=$1 WHERE id=$2 AND "
        "((status='new' AND $1 IN ('cooking','cancelled')) OR "
        "(status='cooking' AND $1='cancelled') OR "
        "(status='cooking' AND $1='on_the_way' AND courier_id IS NOT NULL) OR "
        "(status='on_the_way' AND $1='delivered')) RETURNING id",
        {new_status,to_string(order_id)});
    bool ok = PQntuples(result) > 0;
    PQclear(result);
    if (!ok) throw runtime_error("Заказ не найден или переход статуса недопустим");
}

void show_orders(Database& db, const string& status) {
    PGresult* result = db.query(
        "SELECT o.id,c.name,r.name,COALESCE(k.name,'не назначен'),o.status,"
        "SUM(i.quantity*i.price_at_order) "
        "FROM orders o JOIN customers c ON c.id=o.customer_id "
        "JOIN restaurants r ON r.id=o.restaurant_id "
        "LEFT JOIN couriers k ON k.id=o.courier_id "
        "JOIN order_items i ON i.order_id=o.id "
        "WHERE ($1='' OR o.status=$1) "
        "GROUP BY o.id,c.name,r.name,k.name ORDER BY o.id", {status});
    for (int i=0;i<PQntuples(result);++i)
        cout << "Заказ " << value(result,i,0) << " | " << value(result,i,1)
                  << " | " << value(result,i,2) << " | курьер: " << value(result,i,3)
                  << " | " << value(result,i,4) << " | " << value(result,i,5) << " руб.\n";
    PQclear(result);
}

void show_order_items(Database& db, Id order_id) {
    PGresult* result = db.query(
        "SELECT d.name,i.quantity,i.price_at_order,i.quantity*i.price_at_order "
        "FROM order_items i JOIN dishes d ON d.id=i.dish_id "
        "WHERE i.order_id=$1 ORDER BY d.name", {to_string(order_id)});
    for (int i=0;i<PQntuples(result);++i)
        cout << value(result,i,0) << " | " << value(result,i,1) << " шт. | "
                  << value(result,i,2) << " руб. | итог " << value(result,i,3) << " руб.\n";
    PQclear(result);
}

void show_restaurant_report(Database& db) {
    PGresult* result = db.query(
        "SELECT r.id,r.name,COUNT(DISTINCT o.id),COALESCE(SUM(i.quantity*i.price_at_order),0) "
        "FROM restaurants r LEFT JOIN orders o ON o.restaurant_id=r.id AND o.status='delivered' "
        "LEFT JOIN order_items i ON i.order_id=o.id "
        "GROUP BY r.id,r.name ORDER BY r.id");
    for (int i=0;i<PQntuples(result);++i)
        cout << value(result,i,0) << " | " << value(result,i,1) << " | заказов: "
                  << value(result,i,2) << " | выручка: " << value(result,i,3) << " руб.\n";
    PQclear(result);
}
