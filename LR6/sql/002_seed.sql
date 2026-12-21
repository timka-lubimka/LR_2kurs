INSERT INTO restaurants (name, address) VALUES
('Пицца Дом', 'ул. Ленина, 10'), ('Суши Мир', 'ул. Мира, 5');
INSERT INTO dishes (restaurant_id, name, price) VALUES
(1, 'Маргарита', 550.00), (1, 'Пепперони', 690.00),
(2, 'Филадельфия', 720.00), (2, 'Калифорния', 610.00);
INSERT INTO customers (name, phone, address) VALUES
('Анна', '+70000000001', 'ул. Садовая, 1'),
('Иван', '+70000000002', 'ул. Садовая, 2');
INSERT INTO couriers (name, phone) VALUES
('Пётр', '+70000000003'), ('Олег', '+70000000004');
