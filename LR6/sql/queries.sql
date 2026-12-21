-- Примеры запросов для отчёта. $1, $2 и т. д. — параметры, которые
-- программа передаёт через PQexecParams, а не подставляет в текст SQL.

-- 1. Добавить клиента.
INSERT INTO customers(name,phone,address) VALUES($1,$2,$3) RETURNING id;

-- 2. Добавить ресторан.
INSERT INTO restaurants(name,address) VALUES($1,$2) RETURNING id;

-- 3. Добавить блюдо.
INSERT INTO dishes(restaurant_id,name,price) VALUES($1,$2,$3) RETURNING id;

-- 4. Добавить курьера.
INSERT INTO couriers(name,phone) VALUES($1,$2) RETURNING id;

-- 5. Посмотреть доступные блюда ресторана.
SELECT id,name,price FROM dishes
WHERE restaurant_id=$1 AND available=TRUE ORDER BY name;

-- 6. Создать заказ с позициями в одной транзакции.
BEGIN;
INSERT INTO orders(customer_id,restaurant_id) VALUES($1,$2) RETURNING id;
-- Для каждой выбранной позиции: получить цену и проверить ресторан.
SELECT price FROM dishes
WHERE id=$1 AND restaurant_id=$2 AND available=TRUE FOR UPDATE;
INSERT INTO order_items(order_id,dish_id,quantity,price_at_order)
VALUES($1,$2,$3,$4);
COMMIT;

-- 7. Назначить курьера существующему заказу.
UPDATE orders SET courier_id=$1
WHERE id=$2 AND status IN ('new','cooking')
  AND EXISTS (SELECT 1 FROM couriers WHERE id=$1)
RETURNING id;

-- 8. Сменить статус с проверкой допустимого перехода.
UPDATE orders SET status=$1 WHERE id=$2 AND
 ((status='new' AND $1 IN ('cooking','cancelled')) OR
  (status='cooking' AND $1='cancelled') OR
  (status='cooking' AND $1='on_the_way' AND courier_id IS NOT NULL) OR
  (status='on_the_way' AND $1='delivered'))
RETURNING id;

-- 9. Заказы с клиентом, рестораном, курьером и суммой.
SELECT o.id,c.name,r.name,COALESCE(k.name,'не назначен'),o.status,
       SUM(i.quantity*i.price_at_order)
FROM orders o
JOIN customers c ON c.id=o.customer_id
JOIN restaurants r ON r.id=o.restaurant_id
LEFT JOIN couriers k ON k.id=o.courier_id
JOIN order_items i ON i.order_id=o.id
WHERE ($1='' OR o.status=$1)
GROUP BY o.id,c.name,r.name,k.name ORDER BY o.id;

-- 10. Число доставленных заказов и выручка каждого ресторана.
SELECT r.id,r.name,COUNT(DISTINCT o.id),
       COALESCE(SUM(i.quantity*i.price_at_order),0)
FROM restaurants r
LEFT JOIN orders o ON o.restaurant_id=r.id AND o.status='delivered'
LEFT JOIN order_items i ON i.order_id=o.id
GROUP BY r.id,r.name ORDER BY r.id;

-- Дополнительный запрос: состав заказа.
SELECT d.name,i.quantity,i.price_at_order,i.quantity*i.price_at_order
FROM order_items i JOIN dishes d ON d.id=i.dish_id
WHERE i.order_id=$1 ORDER BY d.name;
