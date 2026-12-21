package orders

import (
	"context"
	"errors"
	"fmt"
	database "lr6go/db"
)

type Item struct {
	DishID   int64
	Quantity int
}

type OrderRow struct {
	ID         int64
	Customer   string
	Restaurant string
	Courier    string
	Status     string
	Total      string
}

type ItemRow struct {
	Dish     string
	Quantity int
	Price    string
	Total    string
}

type ReportRow struct {
	ID         int64
	Restaurant string
	Count      int64
	Revenue    string
}

func Create(ctx context.Context, db *database.DB, customerID, restaurantID int64, items []Item) (int64, error) {
	if len(items) == 0 {
		return 0, errors.New("добавьте хотя бы одно блюдо")
	}
	used := make(map[int64]bool)
	for _, item := range items {
		if item.Quantity <= 0 || used[item.DishID] {
			return 0, errors.New("количество должно быть положительным, блюда не должны повторяться")
		}
		used[item.DishID] = true
	}
	tx, err := db.BeginTx(ctx, nil)
	if err != nil {
		return 0, err
	}
	defer tx.Rollback()
	var exists bool
	err = tx.QueryRowContext(ctx, "SELECT EXISTS(SELECT 1 FROM customers WHERE id=$1)", customerID).Scan(&exists)
	if err != nil {
		return 0, err
	}
	if !exists {
		return 0, errors.New("клиент не найден")
	}
	err = tx.QueryRowContext(ctx, "SELECT EXISTS(SELECT 1 FROM restaurants WHERE id=$1)", restaurantID).Scan(&exists)
	if err != nil {
		return 0, err
	}
	if !exists {
		return 0, errors.New("ресторан не найден")
	}
	var orderID int64
	err = tx.QueryRowContext(ctx, "INSERT INTO orders(customer_id,restaurant_id) VALUES($1,$2) RETURNING id", customerID, restaurantID).Scan(&orderID)
	if err != nil {
		return 0, err
	}
	for _, item := range items {
		var price string
		err = tx.QueryRowContext(ctx, "SELECT price::text FROM dishes WHERE id=$1 AND restaurant_id=$2 AND available=TRUE FOR UPDATE", item.DishID, restaurantID).Scan(&price)
		if errors.Is(err, database.ErrNoRows) {
			return 0, errors.New("блюдо не найдено, недоступно или относится к другому ресторану")
		}
		if err != nil {
			return 0, err
		}
		_, err = tx.ExecContext(ctx, "INSERT INTO order_items(order_id,dish_id,quantity,price_at_order) VALUES($1,$2,$3,$4)", orderID, item.DishID, item.Quantity, price)
		if err != nil {
			return 0, err
		}
	}
	if err := tx.Commit(); err != nil {
		return 0, err
	}
	return orderID, nil
}

func AssignCourier(ctx context.Context, db *database.DB, orderID, courierID int64) error {
	var id int64
	err := db.QueryRowContext(ctx, "UPDATE orders SET courier_id=$1 WHERE id=$2 AND status IN ('new','cooking') AND EXISTS (SELECT 1 FROM couriers WHERE id=$1) RETURNING id", courierID, orderID).Scan(&id)
	if errors.Is(err, database.ErrNoRows) {
		return errors.New("заказ или курьер не найден либо статус не позволяет назначение")
	}
	return err
}

func ChangeStatus(ctx context.Context, db *database.DB, orderID int64, status string) error {
	var id int64
	err := db.QueryRowContext(ctx, `UPDATE orders SET status=$1 WHERE id=$2 AND
((status='new' AND $1 IN ('cooking','cancelled')) OR
 (status='cooking' AND $1='cancelled') OR
 (status='cooking' AND $1='on_the_way' AND courier_id IS NOT NULL) OR
 (status='on_the_way' AND $1='delivered')) RETURNING id`, status, orderID).Scan(&id)
	if errors.Is(err, database.ErrNoRows) {
		return errors.New("заказ не найден или переход статуса недопустим")
	}
	return err
}

func List(ctx context.Context, db *database.DB, status string) ([]OrderRow, error) {
	rows, err := db.QueryContext(ctx, `SELECT o.id,c.name,r.name,COALESCE(k.name,'не назначен'),o.status,
SUM(i.quantity*i.price_at_order)::text
FROM orders o JOIN customers c ON c.id=o.customer_id
JOIN restaurants r ON r.id=o.restaurant_id
LEFT JOIN couriers k ON k.id=o.courier_id
JOIN order_items i ON i.order_id=o.id
WHERE ($1='' OR o.status=$1)
GROUP BY o.id,c.name,r.name,k.name ORDER BY o.id`, status)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var result []OrderRow
	for rows.Next() {
		var row OrderRow
		if err := rows.Scan(&row.ID, &row.Customer, &row.Restaurant, &row.Courier, &row.Status, &row.Total); err != nil {
			return nil, err
		}
		result = append(result, row)
	}
	return result, rows.Err()
}

func Items(ctx context.Context, db *database.DB, orderID int64) ([]ItemRow, error) {
	rows, err := db.QueryContext(ctx, `SELECT d.name,i.quantity,i.price_at_order::text,(i.quantity*i.price_at_order)::text
FROM order_items i JOIN dishes d ON d.id=i.dish_id WHERE i.order_id=$1 ORDER BY d.name`, orderID)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var result []ItemRow
	for rows.Next() {
		var row ItemRow
		if err := rows.Scan(&row.Dish, &row.Quantity, &row.Price, &row.Total); err != nil {
			return nil, err
		}
		result = append(result, row)
	}
	return result, rows.Err()
}

func Report(ctx context.Context, db *database.DB) ([]ReportRow, error) {
	rows, err := db.QueryContext(ctx, `SELECT r.id,r.name,COUNT(DISTINCT o.id),COALESCE(SUM(i.quantity*i.price_at_order),0)::text
FROM restaurants r LEFT JOIN orders o ON o.restaurant_id=r.id AND o.status='delivered'
LEFT JOIN order_items i ON i.order_id=o.id GROUP BY r.id,r.name ORDER BY r.id`)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var result []ReportRow
	for rows.Next() {
		var row ReportRow
		if err := rows.Scan(&row.ID, &row.Restaurant, &row.Count, &row.Revenue); err != nil {
			return nil, err
		}
		result = append(result, row)
	}
	if err := rows.Err(); err != nil {
		return nil, fmt.Errorf("чтение отчёта: %w", err)
	}
	return result, nil
}
