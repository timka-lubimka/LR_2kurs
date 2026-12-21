# План ЛР6: система управления доставкой еды


## 2. Сценарий программы

Оператор добавляет клиентов, рестораны, блюда и курьеров; создаёт заказ из одного или нескольких блюд одного ресторана; назначает курьера; меняет статус заказа; смотрит список заказов, состав заказа и выручку ресторанов. Реальную оплату, геолокацию и авторизацию не добавлять: они не нужны для учебной задачи.

Статусы заказа: `new`, `cooking`, `on_the_way`, `delivered`, `cancelled`. Разрешённые переходы: `new → cooking → on_the_way → delivered`; из `new` и `cooking` возможен `cancelled`. Курьер назначается перед переходом в `on_the_way`.

## 3. Таблицы и связи

Создать `sql/001_schema.sql` с `CREATE TABLE IF NOT EXISTS` и ограничениями:

| Таблица | Основные поля | Связь |
| --- | --- | --- |
| `customers` | `id BIGSERIAL PRIMARY KEY`, `name TEXT NOT NULL`, `phone TEXT NOT NULL UNIQUE`, `address TEXT NOT NULL` | `orders.customer_id → customers.id` |
| `restaurants` | `id BIGSERIAL PRIMARY KEY`, `name TEXT NOT NULL`, `address TEXT NOT NULL` | `dishes.restaurant_id → restaurants.id`; `orders.restaurant_id → restaurants.id` |
| `dishes` | `id BIGSERIAL PRIMARY KEY`, `restaurant_id BIGINT NOT NULL`, `name TEXT NOT NULL`, `price NUMERIC(10,2) NOT NULL CHECK (price > 0)`, `available BOOLEAN NOT NULL DEFAULT TRUE` | внешний ключ на `restaurants(id)` |
| `couriers` | `id BIGSERIAL PRIMARY KEY`, `name TEXT NOT NULL`, `phone TEXT NOT NULL UNIQUE` | `orders.courier_id → couriers.id` |
| `orders` | `id BIGSERIAL PRIMARY KEY`, `customer_id BIGINT NOT NULL`, `restaurant_id BIGINT NOT NULL`, `courier_id BIGINT NULL`, `status TEXT NOT NULL DEFAULT 'new'`, `created_at TIMESTAMPTZ NOT NULL DEFAULT now()` | внешние ключи на клиента, ресторан и курьера; `CHECK` на пять статусов |
| `order_items` | `order_id BIGINT NOT NULL`, `dish_id BIGINT NOT NULL`, `quantity INTEGER NOT NULL CHECK (quantity > 0)`, `price_at_order NUMERIC(10,2) NOT NULL CHECK (price_at_order > 0)`, `PRIMARY KEY (order_id, dish_id)` | внешние ключи на `orders(id)` и `dishes(id)` |

`price_at_order` сохраняет цену при оформлении, чтобы изменение цены блюда не меняло сумму старого заказа. Для учебной целостности при создании заказа в коде проверять, что все блюда принадлежат выбранному ресторану. Все операции создания заказа выполнять в одной транзакции: проверить данные, вставить `orders`, вставить `order_items`, затем `COMMIT`; при ошибке `ROLLBACK`. Удаление связанных заказов каскадом не делать.

Схема для отчёта:

```text
customers 1 ── * orders * ── 1 restaurants 1 ── * dishes
                  │   │                           │
                  │   └─ 0..1 couriers            │
                  └── * order_items * ─────────── 1
```

## 4. Структура проекта

```text
LR6/
  go.mod
  README.md
  PLAN_LR6.md
  .env.example
  sql/
    001_schema.sql
    002_seed.sql
  cmd/lr6/main.go
  internal/db/db.go
  internal/model/model.go
  internal/repository/catalog.go
  internal/repository/orders.go
  internal/repository/reports.go
  internal/service/orders.go
  internal/ui/menu.go
```

- `db.go`: соединение через `database/sql` и драйвер PostgreSQL `pgx/v5/stdlib`, `Ping`, закрытие соединения.
- `model.go`: простые структуры `Customer`, `Restaurant`, `Dish`, `Courier`, `Order`, `OrderItem`.
- `repository`: только SQL-запросы и чтение строк через `Scan`; контекст и параметры передавать явно.
- `service/orders.go`: проверка заказа, принадлежности блюд ресторану, допустимости статусов, транзакция.
- `ui/menu.go`: ввод через консоль, меню и понятные сообщения об ошибках. SQL сюда не помещать.
- `main.go`: загрузить `DATABASE_URL`, подключиться к БД, запустить меню.

Не усложнять код интерфейсами для каждой структуры, веб-сервером или собственной ORM. Один экземпляр `*sql.DB` передать в репозитории. Запросы выполнять через `QueryContext`, `QueryRowContext`, `ExecContext` с `$1`, `$2` и т. д.; строки пользователя не вставлять в SQL конкатенацией.

## 5. Десять запросов и пункты меню

Каждый пункт ниже должен иметь отдельную цель и быть виден при демонстрации. Создание заказа занимает транзакцию из нескольких SQL-операторов, но в отчёте описать его как одну операцию/запрос по назначению. Чтобы число десять не вызывало споров, в листинге `sql/queries.sql` отдельно пронумеровать десять показательных SQL-запросов; дополнительные служебные `SELECT` для проверок можно привести отдельно.

| № | Цель и действие | SQL-основа |
| --- | --- | --- |
| 1 | Добавить клиента | `INSERT INTO customers ... RETURNING id` |
| 2 | Добавить ресторан | `INSERT INTO restaurants ... RETURNING id` |
| 3 | Добавить блюдо ресторана | `INSERT INTO dishes ... RETURNING id` |
| 4 | Добавить курьера | `INSERT INTO couriers ... RETURNING id` |
| 5 | Показать доступные блюда выбранного ресторана | `SELECT ... FROM dishes WHERE restaurant_id = $1 AND available = TRUE ORDER BY name` |
| 6 | Создать заказ с позициями | транзакция: `INSERT INTO orders ... RETURNING id`, затем `INSERT INTO order_items ...` с сохранённой ценой |
| 7 | Назначить курьера заказу | `UPDATE orders SET courier_id = $1 WHERE id = $2 AND status IN (...) RETURNING id` |
| 8 | Изменить статус заказа | `UPDATE orders SET status = $1 WHERE id = $2 RETURNING id`; допустимость перехода проверяет сервис |
| 9 | Показать заказы с клиентом, рестораном, курьером и суммой | `JOIN customers`, `JOIN restaurants`, `LEFT JOIN couriers`, `JOIN order_items`, `GROUP BY`, `SUM(quantity * price_at_order)`, фильтр `WHERE` по статусу или клиенту |
| 10 | Отчёт по ресторанам: число доставленных заказов и выручка | `LEFT JOIN` с доставленными заказами и их позициями, `GROUP BY`, `COUNT(DISTINCT ...)`, `COALESCE(SUM(...), 0)`; рестораны без доставленных заказов тоже показываются |

Для состава конкретного заказа можно добавить отдельный, **одиннадцатый** запрос с `JOIN order_items` и `dishes`. Это удобно для демонстрации и не мешает требованию «десять различных запросов». Также в `sql/queries.sql` стоит показать `DELETE` как необязательный учебный пример, только если он действительно нужен; регламент не требует CRUD по каждой таблице.



