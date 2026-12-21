package catalog

import (
	"context"
	"fmt"
	"lr6go/db"
)

type Dish struct {
	ID    int64
	Name  string
	Price string
}

func AddCustomer(ctx context.Context, db *db.DB, name, phone, address string) (int64, error) {
	var id int64
	err := db.QueryRowContext(ctx, "INSERT INTO customers(name,phone,address) VALUES($1,$2,$3) RETURNING id", name, phone, address).Scan(&id)
	return id, err
}

func AddRestaurant(ctx context.Context, db *db.DB, name, address string) (int64, error) {
	var id int64
	err := db.QueryRowContext(ctx, "INSERT INTO restaurants(name,address) VALUES($1,$2) RETURNING id", name, address).Scan(&id)
	return id, err
}

func AddDish(ctx context.Context, db *db.DB, restaurantID int64, name, price string) (int64, error) {
	var id int64
	err := db.QueryRowContext(ctx, "INSERT INTO dishes(restaurant_id,name,price) VALUES($1,$2,$3) RETURNING id", restaurantID, name, price).Scan(&id)
	return id, err
}

func AddCourier(ctx context.Context, db *db.DB, name, phone string) (int64, error) {
	var id int64
	err := db.QueryRowContext(ctx, "INSERT INTO couriers(name,phone) VALUES($1,$2) RETURNING id", name, phone).Scan(&id)
	return id, err
}

func AvailableDishes(ctx context.Context, db *db.DB, restaurantID int64) ([]Dish, error) {
	rows, err := db.QueryContext(ctx, "SELECT id,name,price::text FROM dishes WHERE restaurant_id=$1 AND available=TRUE ORDER BY name", restaurantID)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var dishes []Dish
	for rows.Next() {
		var dish Dish
		if err := rows.Scan(&dish.ID, &dish.Name, &dish.Price); err != nil {
			return nil, err
		}
		dishes = append(dishes, dish)
	}
	if err := rows.Err(); err != nil {
		return nil, fmt.Errorf("чтение блюд: %w", err)
	}
	return dishes, nil
}
