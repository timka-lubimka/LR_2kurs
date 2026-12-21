-- Представления для таблиц и графиков в pgAdmin.
-- Выполняется после 001_schema.sql. Безопасно запускать повторно.

CREATE OR REPLACE VIEW report_orders AS
SELECT o.id AS "Заказ",
       c.name AS "Клиент",
       r.name AS "Ресторан",
       COALESCE(k.name, 'не назначен') AS "Курьер",
       o.status AS "Статус",
       o.created_at AS "Дата",
       SUM(i.quantity * i.price_at_order) AS "Сумма, руб."
FROM orders o
JOIN customers c ON c.id = o.customer_id
JOIN restaurants r ON r.id = o.restaurant_id
LEFT JOIN couriers k ON k.id = o.courier_id
JOIN order_items i ON i.order_id = o.id
GROUP BY o.id, c.name, r.name, k.name;

CREATE OR REPLACE VIEW report_restaurants AS
SELECT r.name AS "Ресторан",
       COUNT(DISTINCT o.id) AS "Доставлено заказов",
       COALESCE(SUM(i.quantity * i.price_at_order), 0) AS "Выручка, руб."
FROM restaurants r
LEFT JOIN orders o ON o.restaurant_id = r.id AND o.status = 'delivered'
LEFT JOIN order_items i ON i.order_id = o.id
GROUP BY r.id, r.name;

CREATE OR REPLACE VIEW report_statuses AS
SELECT s.status AS "Статус",
       COUNT(o.id) AS "Количество заказов"
FROM (VALUES ('new'), ('cooking'), ('on_the_way'), ('delivered'), ('cancelled')) AS s(status)
LEFT JOIN orders o ON o.status = s.status
GROUP BY s.status;

CREATE OR REPLACE VIEW report_daily_revenue AS
SELECT o.created_at::date AS "Дата",
       COUNT(DISTINCT o.id) AS "Доставлено заказов",
       SUM(i.quantity * i.price_at_order) AS "Выручка, руб."
FROM orders o
JOIN order_items i ON i.order_id = o.id
WHERE o.status = 'delivered'
GROUP BY o.created_at::date;
