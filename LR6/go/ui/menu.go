package ui

import (
	"bufio"
	"context"
	"errors"
	"fmt"
	"io"
	"lr6go/db"
	"math"
	"os"
	"strconv"
	"strings"

	"lr6go/catalog"
	"lr6go/orders"
)

type Menu struct {
	reader *bufio.Reader
	db     *db.DB
}

func Run(db *db.DB) {
	menu := Menu{reader: bufio.NewReader(os.Stdin), db: db}
	for {
		fmt.Println("\n1 Клиент  2 Ресторан  3 Блюдо  4 Курьер  5 Меню ресторана")
		fmt.Println("6 Новый заказ  7 Назначить курьера  8 Статус заказа")
		fmt.Println("9 Список заказов  10 Отчёт  11 Состав заказа  0 Выход")
		choice, err := menu.text("Выбор: ")
		if err != nil {
			return
		}
		if choice == "0" {
			return
		}
		if err := menu.action(choice); err != nil {
			fmt.Println("Ошибка:", err)
			if errors.Is(err, io.EOF) {
				return
			}
		}
	}
}

func (m *Menu) text(prompt string) (string, error) {
	fmt.Print(prompt)
	line, err := m.reader.ReadString('\n')
	if err != nil && !errors.Is(err, io.EOF) {
		return "", err
	}
	if errors.Is(err, io.EOF) && line == "" {
		return "", io.EOF
	}
	return strings.TrimSpace(line), nil
}

func (m *Menu) number(prompt string) (int64, error) {
	text, err := m.text(prompt)
	if err != nil {
		return 0, err
	}
	value, err := strconv.ParseInt(text, 10, 64)
	if err != nil || value <= 0 {
		return 0, errors.New("введите положительное целое число")
	}
	return value, nil
}

func (m *Menu) action(choice string) error {
	ctx := context.Background()
	switch choice {
	case "1":
		name, err := m.text("Имя: ")
		if err != nil {
			return err
		}
		phone, err := m.text("Телефон: ")
		if err != nil {
			return err
		}
		address, err := m.text("Адрес: ")
		if err != nil {
			return err
		}
		id, err := catalog.AddCustomer(ctx, m.db, name, phone, address)
		if err == nil {
			fmt.Println("ID:", id)
		}
		return err
	case "2":
		name, err := m.text("Название: ")
		if err != nil {
			return err
		}
		address, err := m.text("Адрес: ")
		if err != nil {
			return err
		}
		id, err := catalog.AddRestaurant(ctx, m.db, name, address)
		if err == nil {
			fmt.Println("ID:", id)
		}
		return err
	case "3":
		restaurant, err := m.number("ID ресторана: ")
		if err != nil {
			return err
		}
		name, err := m.text("Название: ")
		if err != nil {
			return err
		}
		price, err := m.text("Цена: ")
		if err != nil {
			return err
		}
		id, err := catalog.AddDish(ctx, m.db, restaurant, name, price)
		if err == nil {
			fmt.Println("ID:", id)
		}
		return err
	case "4":
		name, err := m.text("Имя: ")
		if err != nil {
			return err
		}
		phone, err := m.text("Телефон: ")
		if err != nil {
			return err
		}
		id, err := catalog.AddCourier(ctx, m.db, name, phone)
		if err == nil {
			fmt.Println("ID:", id)
		}
		return err
	case "5":
		restaurant, err := m.number("ID ресторана: ")
		if err != nil {
			return err
		}
		dishes, err := catalog.AvailableDishes(ctx, m.db, restaurant)
		if err != nil {
			return err
		}
		for _, dish := range dishes {
			fmt.Printf("%d | %s | %s руб.\n", dish.ID, dish.Name, dish.Price)
		}
		return nil
	case "6":
		customer, err := m.number("ID клиента: ")
		if err != nil {
			return err
		}
		restaurant, err := m.number("ID ресторана: ")
		if err != nil {
			return err
		}
		count, err := m.number("Сколько разных блюд: ")
		if err != nil {
			return err
		}
		if count > 100 {
			return errors.New("слишком много блюд")
		}
		var items []orders.Item
		for i := int64(0); i < count; i++ {
			dish, err := m.number("ID блюда: ")
			if err != nil {
				return err
			}
			quantity, err := m.number("Количество: ")
			if err != nil {
				return err
			}
			if quantity > math.MaxInt32 {
				return errors.New("слишком большое количество")
			}
			items = append(items, orders.Item{DishID: dish, Quantity: int(quantity)})
		}
		id, err := orders.Create(ctx, m.db, customer, restaurant, items)
		if err == nil {
			fmt.Println("Заказ создан, ID:", id)
		}
		return err
	case "7":
		order, err := m.number("ID заказа: ")
		if err != nil {
			return err
		}
		courier, err := m.number("ID курьера: ")
		if err != nil {
			return err
		}
		err = orders.AssignCourier(ctx, m.db, order, courier)
		if err == nil {
			fmt.Println("Курьер назначен")
		}
		return err
	case "8":
		order, err := m.number("ID заказа: ")
		if err != nil {
			return err
		}
		status, err := m.text("Новый статус (cooking/on_the_way/delivered/cancelled): ")
		if err != nil {
			return err
		}
		err = orders.ChangeStatus(ctx, m.db, order, status)
		if err == nil {
			fmt.Println("Статус изменён")
		}
		return err
	case "9":
		status, err := m.text("Фильтр по статусу (пусто = все): ")
		if err != nil {
			return err
		}
		rows, err := orders.List(ctx, m.db, status)
		if err != nil {
			return err
		}
		for _, row := range rows {
			fmt.Printf("Заказ %d | %s | %s | курьер: %s | %s | %s руб.\n", row.ID, row.Customer, row.Restaurant, row.Courier, row.Status, row.Total)
		}
		return nil
	case "10":
		rows, err := orders.Report(ctx, m.db)
		if err != nil {
			return err
		}
		for _, row := range rows {
			fmt.Printf("%d | %s | заказов: %d | выручка: %s руб.\n", row.ID, row.Restaurant, row.Count, row.Revenue)
		}
		return nil
	case "11":
		order, err := m.number("ID заказа: ")
		if err != nil {
			return err
		}
		rows, err := orders.Items(ctx, m.db, order)
		if err != nil {
			return err
		}
		for _, row := range rows {
			fmt.Printf("%s | %d шт. | %s руб. | итог %s руб.\n", row.Dish, row.Quantity, row.Price, row.Total)
		}
		return nil
	default:
		fmt.Println("Нет такого пункта")
		return nil
	}
}
