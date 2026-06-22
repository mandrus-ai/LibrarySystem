-- ============================================================
-- 02_test_data.sql
-- Тестовые данные для library_rental_db
-- Скрипт можно запускать повторно: данные очищаются и создаются заново.
-- Перед запуском должна быть создана структура из 01_create_database.sql.
-- ============================================================

BEGIN;

-- Очистка данных и сброс identity-счетчиков.
TRUNCATE TABLE
    return_categories,
    return_penalties,
    penalties,
    book_returns,
    book_loans,
    book_copies,
    books,
    tariffs,
    reader_categories,
    categories,
    readers,
    users,
    roles
RESTART IDENTITY CASCADE;

-- На случай запуска на старой версии схемы.
ALTER TABLE users ADD COLUMN IF NOT EXISTS is_protected BOOLEAN NOT NULL DEFAULT FALSE;


-- ============================================================
-- Роли
-- ============================================================

INSERT INTO roles (role_name, permissions)
VALUES
    ('admin', 'Полный доступ к данным системы, включая управление пользователями, ролями, читателями, книгами, выдачами, возвратами, тарифами и отчетами'),
    ('librarian', 'Работа с читателями, книгами, экземплярами, выдачами и возвратами'),
    ('accountant', 'Работа с финансовыми отчетами, историей возвратов и тарифами');


-- ============================================================
-- Пользователи
-- Пароли в открытом виде в БД не хранятся, ниже записаны SHA-256 хэши.
-- admin      / Admin123!    — защищенный первичный администратор
-- admin2     / Admin123!2   — обычный администратор
-- mandrus    / v2200erT!    — библиотекарь
-- mandrus2   / v2200erT!    — бухгалтер
-- ============================================================

INSERT INTO users (id_role, login, password_hash, is_protected)
VALUES
    ((SELECT id_role FROM roles WHERE role_name = 'admin'), 'admin', '3eb3fe66b31e3b4d10fa70b5cad49c7112294af6ae4e476a1c405155d45aa121', TRUE),
    ((SELECT id_role FROM roles WHERE role_name = 'admin'), 'admin2', 'b5ac1c9b82948b21fd638008dab810a1b6402759806ef260aeb7ed98ef84338e', FALSE),
    ((SELECT id_role FROM roles WHERE role_name = 'librarian'), 'mandrus', '4a1b86b950bac8209318bdf9472873663bcff6d39f2a86fb45e3b8fb6afdb2c4', FALSE),
    ((SELECT id_role FROM roles WHERE role_name = 'accountant'), 'mandrus2', '4a1b86b950bac8209318bdf9472873663bcff6d39f2a86fb45e3b8fb6afdb2c4', FALSE);


-- ============================================================
-- Читатели
-- У двух читателей одинаковая фамилия и одинаковый телефон:
-- Смирнов Илья и Смирнов Кирилл, телефон 79001234504.
-- Это показывает, что surrogate id нужен, а персональные данные не всегда дают надежный ключ.
-- ============================================================

INSERT INTO readers (last_name, first_name, middle_name, address, phone)
VALUES
    ('Иванов', 'Алексей', 'Петрович', 'г. Москва, ул. Тверская, д. 10', '79001234501'),
    ('Петров', 'Дмитрий', 'Сергеевич', 'г. Москва, ул. Арбат, д. 7', '79001234502'),
    ('Сидорова', 'Мария', 'Андреевна', 'г. Москва, Ленинский пр-т, д. 21', '79001234503'),
    ('Смирнов', 'Илья', 'Олегович', 'г. Москва, ул. Новая, д. 4', '79001234504'),
    ('Смирнов', 'Кирилл', 'Игоревич', 'г. Москва, ул. Старая, д. 8', '79001234504'),
    ('Кузнецова', 'Анна', 'Викторовна', 'г. Москва, ул. Лесная, д. 12', '79001234506'),
    ('Попов', 'Никита', 'Алексеевич', 'г. Москва, ул. Садовая, д. 5', '79001234507'),
    ('Васильева', 'Екатерина', 'Романовна', 'г. Москва, ул. Мира, д. 17', '79001234508'),
    ('Соколов', 'Артем', 'Денисович', 'г. Москва, ул. Профсоюзная, д. 31', '79001234509'),
    ('Михайлова', 'Полина', 'Ильинична', 'г. Москва, ул. Академика Янгеля, д. 3', '79001234510'),
    ('Новиков', 'Максим', 'Евгеньевич', 'г. Москва, ул. Дмитровская, д. 15', '79001234511'),
    ('Федорова', 'Дарья', 'Павловна', 'г. Москва, ул. Яхромская, д. 6', '79001234512'),
    ('Морозов', 'Роман', 'Артемович', 'г. Москва, ул. Бескудниковская, д. 2', '79001234513'),
    ('Волкова', 'Алина', 'Станиславовна', 'г. Москва, ул. Дубнинская, д. 11', '79001234514'),
    ('Алексеев', 'Глеб', 'Михайлович', 'г. Москва, ул. Ангарская, д. 9', '79001234515'),
    ('Лебедева', 'Софья', 'Николаевна', 'г. Москва, ул. Фестивальная, д. 14', '79001234516'),
    ('Семенов', 'Матвей', 'Константинович', 'г. Москва, ул. Петрозаводская, д. 1', '79001234517'),
    ('Егорова', 'Вера', 'Александровна', 'г. Москва, ул. Зеленоградская, д. 19', '79001234518'),
    ('Павлов', 'Даниил', 'Владимирович', 'г. Москва, ул. Клязьминская, д. 20', '79001234519'),
    ('Козлова', 'Елизавета', 'Дмитриевна', 'г. Москва, ул. Базовская, д. 22', '79001234520'),
    ('Степанов', 'Тимур', 'Русланович', 'г. Москва, ул. Флотская, д. 25', '79001234521'),
    ('Никитина', 'Ксения', 'Олеговна', 'г. Москва, ул. Онежская, д. 18', '79001234522'),
    ('Орлов', 'Владислав', 'Юрьевич', 'г. Москва, ул. Смольная, д. 16', '79001234523'),
    ('Андреева', 'Милана', 'Сергеевна', 'г. Москва, ул. Беломорская, д. 13', '79001234524'),
    ('Макаров', 'Павел', 'Иванович', 'г. Москва, ул. Лавочкина, д. 27', '79001234525'),
    ('Захарова', 'Арина', 'Петровна', 'г. Москва, ул. Кронштадтский б-р, д. 30', '79001234526'),
    ('Зайцев', 'Егор', 'Андреевич', 'г. Москва, ул. Нарвская, д. 32', '79001234527'),
    ('Соловьева', 'Наталья', 'Геннадьевна', 'г. Москва, ул. Сенежская, д. 34', '79001234528'),
    ('Борисов', 'Леонид', 'Федорович', 'г. Москва, ул. Фестивальная, д. 40', '79001234529'),
    ('Григорьева', 'Ольга', 'Васильевна', 'г. Москва, ул. Коптевская, д. 44', '79001234530');


-- ============================================================
-- Категории читателей и скидки
-- ============================================================

INSERT INTO categories (category_name, category_description, discount_percent)
VALUES
    ('Студенческая', 'Скидка для студентов при предъявлении студенческого билета', 15.00),
    ('Пенсионная', 'Скидка для пенсионеров', 20.00),
    ('Постоянный клиент', 'Скидка для читателей, часто пользующихся прокатом', 10.00),
    ('Школьная', 'Скидка для школьников', 10.00),
    ('Социальная', 'Повышенная льгота для социально незащищенных категорий', 25.00);

INSERT INTO reader_categories (id_reader, id_category)
SELECT r.id_reader, c.id_category
FROM readers r, categories c
WHERE
    (r.last_name = 'Иванов' AND r.first_name = 'Алексей' AND c.category_name IN ('Студенческая', 'Постоянный клиент'))
 OR (r.last_name = 'Петров' AND r.first_name = 'Дмитрий' AND c.category_name = 'Пенсионная')
 OR (r.last_name = 'Сидорова' AND r.first_name = 'Мария' AND c.category_name IN ('Студенческая', 'Социальная'))
 OR (r.last_name = 'Кузнецова' AND r.first_name = 'Анна' AND c.category_name = 'Постоянный клиент')
 OR (r.last_name = 'Попов' AND r.first_name = 'Никита' AND c.category_name = 'Школьная')
 OR (r.last_name = 'Васильева' AND r.first_name = 'Екатерина' AND c.category_name IN ('Студенческая', 'Постоянный клиент'))
 OR (r.last_name = 'Новиков' AND r.first_name = 'Максим' AND c.category_name = 'Студенческая')
 OR (r.last_name = 'Федорова' AND r.first_name = 'Дарья' AND c.category_name = 'Постоянный клиент')
 OR (r.last_name = 'Борисов' AND r.first_name = 'Леонид' AND c.category_name = 'Пенсионная');


-- ============================================================
-- Тарифы
-- Формула итоговой стоимости возврата в приложении:
-- (стоимость_дня × количество_дней + минимальная_стоимость) × (1 - скидка / 100) + штраф
-- ============================================================

INSERT INTO tariffs (tariff_name, deposit_amount, min_cost, cost_per_day, value_category)
VALUES
    ('Обычный тариф', 500.00, 100.00, 30.00, 'обычная'),
    ('Редкий фонд', 1200.00, 200.00, 60.00, 'редкая'),
    ('Сверхредкий фонд', 3000.00, 400.00, 120.00, 'сверхредкая'),
    ('Уникальный фонд', 8000.00, 800.00, 250.00, 'уникальная');


-- ============================================================
-- Книги
-- Есть совпадающее название с разными авторами: "Идиот".
-- ============================================================

INSERT INTO books (id_tariff, title, author, genre)
VALUES
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'уникальная'), 'Мастер и Маргарита', 'Михаил Булгаков', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'редкая'), 'Преступление и наказание', 'Федор Достоевский', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'уникальная'), 'Война и мир', 'Лев Толстой', 'роман-эпопея'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'редкая'), 'Анна Каренина', 'Лев Толстой', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'редкая'), 'Евгений Онегин', 'Александр Пушкин', 'роман в стихах'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Герой нашего времени', 'Михаил Лермонтов', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Отцы и дети', 'Иван Тургенев', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Обломов', 'Иван Гончаров', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'редкая'), 'Тихий Дон', 'Михаил Шолохов', 'роман-эпопея'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'редкая'), 'Доктор Живаго', 'Борис Пастернак', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'сверхредкая'), 'Пикник на обочине', 'Аркадий и Борис Стругацкие', 'фантастика'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'редкая'), 'Трудно быть богом', 'Аркадий и Борис Стругацкие', 'фантастика'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Метро 2033', 'Дмитрий Глуховский', 'постапокалипсис'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), '1984', 'Джордж Оруэлл', 'антиутопия'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Скотный двор', 'Джордж Оруэлл', 'антиутопия'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Убить пересмешника', 'Харпер Ли', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Великий Гэтсби', 'Фрэнсис Скотт Фицджеральд', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Над пропастью во ржи', 'Джером Сэлинджер', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'сверхредкая'), 'Властелин колец', 'Джон Р. Р. Толкин', 'фэнтези'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Хоббит', 'Джон Р. Р. Толкин', 'фэнтези'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Гарри Поттер и философский камень', 'Джоан Роулинг', 'фэнтези'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Гарри Поттер и Тайная комната', 'Джоан Роулинг', 'фэнтези'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'редкая'), 'Дюна', 'Фрэнк Герберт', 'фантастика'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Основание', 'Айзек Азимов', 'фантастика'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Автостопом по галактике', 'Дуглас Адамс', 'фантастика'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Сто лет одиночества', 'Габриэль Гарсиа Маркес', 'магический реализм'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Алхимик', 'Пауло Коэльо', 'роман-притча'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Маленький принц', 'Антуан де Сент-Экзюпери', 'философская сказка'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Идиот', 'Федор Достоевский', 'роман'),
    ((SELECT id_tariff FROM tariffs WHERE value_category = 'обычная'), 'Идиот', 'Элиф Батуман', 'роман');


-- ============================================================
-- Экземпляры книг
-- У 28 книг по 6 экземпляров, у двух уникальных книг по 1 экземпляру.
-- Все экземпляры сначала создаются доступными; статусы "выдан" ставятся триггерами после вставки выдач.
-- ============================================================

INSERT INTO book_copies (id_book, inventory_number, copy_status, copy_condition)
VALUES
    ((SELECT id_book FROM books WHERE title = 'Мастер и Маргарита' AND author = 'Михаил Булгаков'), '01001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Преступление и наказание' AND author = 'Федор Достоевский'), '02001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Преступление и наказание' AND author = 'Федор Достоевский'), '02002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Преступление и наказание' AND author = 'Федор Достоевский'), '02003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Преступление и наказание' AND author = 'Федор Достоевский'), '02004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Преступление и наказание' AND author = 'Федор Достоевский'), '02005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Преступление и наказание' AND author = 'Федор Достоевский'), '02006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Война и мир' AND author = 'Лев Толстой'), '03001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Анна Каренина' AND author = 'Лев Толстой'), '04001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Анна Каренина' AND author = 'Лев Толстой'), '04002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Анна Каренина' AND author = 'Лев Толстой'), '04003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Анна Каренина' AND author = 'Лев Толстой'), '04004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Анна Каренина' AND author = 'Лев Толстой'), '04005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Анна Каренина' AND author = 'Лев Толстой'), '04006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Евгений Онегин' AND author = 'Александр Пушкин'), '05001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Евгений Онегин' AND author = 'Александр Пушкин'), '05002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Евгений Онегин' AND author = 'Александр Пушкин'), '05003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Евгений Онегин' AND author = 'Александр Пушкин'), '05004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Евгений Онегин' AND author = 'Александр Пушкин'), '05005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Евгений Онегин' AND author = 'Александр Пушкин'), '05006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Герой нашего времени' AND author = 'Михаил Лермонтов'), '06001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Герой нашего времени' AND author = 'Михаил Лермонтов'), '06002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Герой нашего времени' AND author = 'Михаил Лермонтов'), '06003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Герой нашего времени' AND author = 'Михаил Лермонтов'), '06004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Герой нашего времени' AND author = 'Михаил Лермонтов'), '06005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Герой нашего времени' AND author = 'Михаил Лермонтов'), '06006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Отцы и дети' AND author = 'Иван Тургенев'), '07001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Отцы и дети' AND author = 'Иван Тургенев'), '07002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Отцы и дети' AND author = 'Иван Тургенев'), '07003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Отцы и дети' AND author = 'Иван Тургенев'), '07004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Отцы и дети' AND author = 'Иван Тургенев'), '07005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Отцы и дети' AND author = 'Иван Тургенев'), '07006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Обломов' AND author = 'Иван Гончаров'), '08001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Обломов' AND author = 'Иван Гончаров'), '08002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Обломов' AND author = 'Иван Гончаров'), '08003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Обломов' AND author = 'Иван Гончаров'), '08004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Обломов' AND author = 'Иван Гончаров'), '08005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Обломов' AND author = 'Иван Гончаров'), '08006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Тихий Дон' AND author = 'Михаил Шолохов'), '09001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Тихий Дон' AND author = 'Михаил Шолохов'), '09002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Тихий Дон' AND author = 'Михаил Шолохов'), '09003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Тихий Дон' AND author = 'Михаил Шолохов'), '09004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Тихий Дон' AND author = 'Михаил Шолохов'), '09005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Тихий Дон' AND author = 'Михаил Шолохов'), '09006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Доктор Живаго' AND author = 'Борис Пастернак'), '10001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Доктор Живаго' AND author = 'Борис Пастернак'), '10002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Доктор Живаго' AND author = 'Борис Пастернак'), '10003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Доктор Живаго' AND author = 'Борис Пастернак'), '10004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Доктор Живаго' AND author = 'Борис Пастернак'), '10005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Доктор Живаго' AND author = 'Борис Пастернак'), '10006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Пикник на обочине' AND author = 'Аркадий и Борис Стругацкие'), '11001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Пикник на обочине' AND author = 'Аркадий и Борис Стругацкие'), '11002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Пикник на обочине' AND author = 'Аркадий и Борис Стругацкие'), '11003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Пикник на обочине' AND author = 'Аркадий и Борис Стругацкие'), '11004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Пикник на обочине' AND author = 'Аркадий и Борис Стругацкие'), '11005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Пикник на обочине' AND author = 'Аркадий и Борис Стругацкие'), '11006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Трудно быть богом' AND author = 'Аркадий и Борис Стругацкие'), '12001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Трудно быть богом' AND author = 'Аркадий и Борис Стругацкие'), '12002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Трудно быть богом' AND author = 'Аркадий и Борис Стругацкие'), '12003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Трудно быть богом' AND author = 'Аркадий и Борис Стругацкие'), '12004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Трудно быть богом' AND author = 'Аркадий и Борис Стругацкие'), '12005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Трудно быть богом' AND author = 'Аркадий и Борис Стругацкие'), '12006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Метро 2033' AND author = 'Дмитрий Глуховский'), '13001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Метро 2033' AND author = 'Дмитрий Глуховский'), '13002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Метро 2033' AND author = 'Дмитрий Глуховский'), '13003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Метро 2033' AND author = 'Дмитрий Глуховский'), '13004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Метро 2033' AND author = 'Дмитрий Глуховский'), '13005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Метро 2033' AND author = 'Дмитрий Глуховский'), '13006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = '1984' AND author = 'Джордж Оруэлл'), '14001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = '1984' AND author = 'Джордж Оруэлл'), '14002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = '1984' AND author = 'Джордж Оруэлл'), '14003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = '1984' AND author = 'Джордж Оруэлл'), '14004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = '1984' AND author = 'Джордж Оруэлл'), '14005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = '1984' AND author = 'Джордж Оруэлл'), '14006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Скотный двор' AND author = 'Джордж Оруэлл'), '15001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Скотный двор' AND author = 'Джордж Оруэлл'), '15002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Скотный двор' AND author = 'Джордж Оруэлл'), '15003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Скотный двор' AND author = 'Джордж Оруэлл'), '15004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Скотный двор' AND author = 'Джордж Оруэлл'), '15005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Скотный двор' AND author = 'Джордж Оруэлл'), '15006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Убить пересмешника' AND author = 'Харпер Ли'), '16001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Убить пересмешника' AND author = 'Харпер Ли'), '16002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Убить пересмешника' AND author = 'Харпер Ли'), '16003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Убить пересмешника' AND author = 'Харпер Ли'), '16004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Убить пересмешника' AND author = 'Харпер Ли'), '16005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Убить пересмешника' AND author = 'Харпер Ли'), '16006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Великий Гэтсби' AND author = 'Фрэнсис Скотт Фицджеральд'), '17001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Великий Гэтсби' AND author = 'Фрэнсис Скотт Фицджеральд'), '17002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Великий Гэтсби' AND author = 'Фрэнсис Скотт Фицджеральд'), '17003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Великий Гэтсби' AND author = 'Фрэнсис Скотт Фицджеральд'), '17004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Великий Гэтсби' AND author = 'Фрэнсис Скотт Фицджеральд'), '17005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Великий Гэтсби' AND author = 'Фрэнсис Скотт Фицджеральд'), '17006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Над пропастью во ржи' AND author = 'Джером Сэлинджер'), '18001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Над пропастью во ржи' AND author = 'Джером Сэлинджер'), '18002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Над пропастью во ржи' AND author = 'Джером Сэлинджер'), '18003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Над пропастью во ржи' AND author = 'Джером Сэлинджер'), '18004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Над пропастью во ржи' AND author = 'Джером Сэлинджер'), '18005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Над пропастью во ржи' AND author = 'Джером Сэлинджер'), '18006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Властелин колец' AND author = 'Джон Р. Р. Толкин'), '19001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Властелин колец' AND author = 'Джон Р. Р. Толкин'), '19002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Властелин колец' AND author = 'Джон Р. Р. Толкин'), '19003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Властелин колец' AND author = 'Джон Р. Р. Толкин'), '19004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Властелин колец' AND author = 'Джон Р. Р. Толкин'), '19005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Властелин колец' AND author = 'Джон Р. Р. Толкин'), '19006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Хоббит' AND author = 'Джон Р. Р. Толкин'), '20001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Хоббит' AND author = 'Джон Р. Р. Толкин'), '20002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Хоббит' AND author = 'Джон Р. Р. Толкин'), '20003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Хоббит' AND author = 'Джон Р. Р. Толкин'), '20004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Хоббит' AND author = 'Джон Р. Р. Толкин'), '20005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Хоббит' AND author = 'Джон Р. Р. Толкин'), '20006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и философский камень' AND author = 'Джоан Роулинг'), '21001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и философский камень' AND author = 'Джоан Роулинг'), '21002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и философский камень' AND author = 'Джоан Роулинг'), '21003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и философский камень' AND author = 'Джоан Роулинг'), '21004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и философский камень' AND author = 'Джоан Роулинг'), '21005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и философский камень' AND author = 'Джоан Роулинг'), '21006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и Тайная комната' AND author = 'Джоан Роулинг'), '22001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и Тайная комната' AND author = 'Джоан Роулинг'), '22002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и Тайная комната' AND author = 'Джоан Роулинг'), '22003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и Тайная комната' AND author = 'Джоан Роулинг'), '22004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и Тайная комната' AND author = 'Джоан Роулинг'), '22005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Гарри Поттер и Тайная комната' AND author = 'Джоан Роулинг'), '22006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Дюна' AND author = 'Фрэнк Герберт'), '23001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Дюна' AND author = 'Фрэнк Герберт'), '23002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Дюна' AND author = 'Фрэнк Герберт'), '23003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Дюна' AND author = 'Фрэнк Герберт'), '23004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Дюна' AND author = 'Фрэнк Герберт'), '23005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Дюна' AND author = 'Фрэнк Герберт'), '23006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Основание' AND author = 'Айзек Азимов'), '24001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Основание' AND author = 'Айзек Азимов'), '24002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Основание' AND author = 'Айзек Азимов'), '24003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Основание' AND author = 'Айзек Азимов'), '24004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Основание' AND author = 'Айзек Азимов'), '24005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Основание' AND author = 'Айзек Азимов'), '24006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Автостопом по галактике' AND author = 'Дуглас Адамс'), '25001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Автостопом по галактике' AND author = 'Дуглас Адамс'), '25002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Автостопом по галактике' AND author = 'Дуглас Адамс'), '25003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Автостопом по галактике' AND author = 'Дуглас Адамс'), '25004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Автостопом по галактике' AND author = 'Дуглас Адамс'), '25005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Автостопом по галактике' AND author = 'Дуглас Адамс'), '25006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Сто лет одиночества' AND author = 'Габриэль Гарсиа Маркес'), '26001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Сто лет одиночества' AND author = 'Габриэль Гарсиа Маркес'), '26002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Сто лет одиночества' AND author = 'Габриэль Гарсиа Маркес'), '26003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Сто лет одиночества' AND author = 'Габриэль Гарсиа Маркес'), '26004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Сто лет одиночества' AND author = 'Габриэль Гарсиа Маркес'), '26005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Сто лет одиночества' AND author = 'Габриэль Гарсиа Маркес'), '26006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Алхимик' AND author = 'Пауло Коэльо'), '27001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Алхимик' AND author = 'Пауло Коэльо'), '27002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Алхимик' AND author = 'Пауло Коэльо'), '27003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Алхимик' AND author = 'Пауло Коэльо'), '27004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Алхимик' AND author = 'Пауло Коэльо'), '27005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Алхимик' AND author = 'Пауло Коэльо'), '27006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Маленький принц' AND author = 'Антуан де Сент-Экзюпери'), '28001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Маленький принц' AND author = 'Антуан де Сент-Экзюпери'), '28002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Маленький принц' AND author = 'Антуан де Сент-Экзюпери'), '28003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Маленький принц' AND author = 'Антуан де Сент-Экзюпери'), '28004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Маленький принц' AND author = 'Антуан де Сент-Экзюпери'), '28005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Маленький принц' AND author = 'Антуан де Сент-Экзюпери'), '28006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Федор Достоевский'), '29001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Федор Достоевский'), '29002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Федор Достоевский'), '29003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Федор Достоевский'), '29004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Федор Достоевский'), '29005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Федор Достоевский'), '29006', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Элиф Батуман'), '30001', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Элиф Батуман'), '30002', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Элиф Батуман'), '30003', 'доступен', 'хорошее'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Элиф Батуман'), '30004', 'доступен', 'удовлетворительное'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Элиф Батуман'), '30005', 'доступен', 'отличное'),
    ((SELECT id_book FROM books WHERE title = 'Идиот' AND author = 'Элиф Батуман'), '30006', 'доступен', 'хорошее');


-- ============================================================
-- Штрафы
-- Суммы условные, но приближены к типовым библиотечным сценариям:
-- просрочка, повреждение, утрата, обработка/восстановление экземпляра.
-- ============================================================

INSERT INTO penalties (penalty_type, amount, penalty_description)
VALUES
    ('Просрочка возврата', 150.00, 'Фиксированный штраф за возврат позже плановой даты'),
    ('Повреждение обложки', 300.00, 'Компенсация за повреждение обложки или переплета'),
    ('Повреждение страниц', 600.00, 'Компенсация за порчу страниц, пометки, разрывы или залитие'),
    ('Утрата книги', 2000.00, 'Компенсация при невозможности вернуть экземпляр'),
    ('Утеря инвентарной метки', 100.00, 'Восстановление штрихкода или инвентарной метки'),
    ('Загрязнение экземпляра', 250.00, 'Очистка или частичное восстановление экземпляра');


-- ============================================================
-- Возвращенные выдачи
-- Сначала создается выдача, затем возврат; триггеры автоматически меняют статусы экземпляров.
-- ============================================================

WITH
new_loan AS (
    INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
    SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 28, CURRENT_DATE - 14, t.deposit_amount
    FROM book_copies bc
    JOIN books b ON bc.id_book = b.id_book
    JOIN tariffs t ON b.id_tariff = t.id_tariff
    JOIN readers r ON r.last_name = 'Иванов' AND r.first_name = 'Алексей'
    WHERE bc.inventory_number = '02001'
    RETURNING id_loan
),
new_return AS (
    INSERT INTO book_returns (id_loan, actual_return_date)
    SELECT id_loan, CURRENT_DATE - 13
    FROM new_loan
    RETURNING id_return
),
inserted_penalties AS (
    INSERT INTO return_penalties (id_return, id_penalty)
    SELECT nr.id_return, p.id_penalty
    FROM new_return nr
    JOIN penalties p ON p.penalty_type IN ('Просрочка возврата')
    RETURNING id_return
)
INSERT INTO return_categories (id_return, id_category)
SELECT nr.id_return, c.id_category
FROM new_return nr
JOIN categories c ON c.category_name IN ('Студенческая', 'Постоянный клиент');

WITH
new_loan AS (
    INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
    SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 18, CURRENT_DATE - 5, t.deposit_amount
    FROM book_copies bc
    JOIN books b ON bc.id_book = b.id_book
    JOIN tariffs t ON b.id_tariff = t.id_tariff
    JOIN readers r ON r.last_name = 'Иванов' AND r.first_name = 'Алексей'
    WHERE bc.inventory_number = '14001'
    RETURNING id_loan
),
new_return AS (
    INSERT INTO book_returns (id_loan, actual_return_date)
    SELECT id_loan, CURRENT_DATE - 4
    FROM new_loan
    RETURNING id_return
)
INSERT INTO return_categories (id_return, id_category)
SELECT nr.id_return, c.id_category
FROM new_return nr
JOIN categories c ON c.category_name IN ('Постоянный клиент');

WITH
new_loan AS (
    INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
    SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 20, CURRENT_DATE - 7, t.deposit_amount
    FROM book_copies bc
    JOIN books b ON bc.id_book = b.id_book
    JOIN tariffs t ON b.id_tariff = t.id_tariff
    JOIN readers r ON r.last_name = 'Сидорова' AND r.first_name = 'Мария'
    WHERE bc.inventory_number = '23001'
    RETURNING id_loan
),
new_return AS (
    INSERT INTO book_returns (id_loan, actual_return_date)
    SELECT id_loan, CURRENT_DATE - 7
    FROM new_loan
    RETURNING id_return
),
inserted_penalties AS (
    INSERT INTO return_penalties (id_return, id_penalty)
    SELECT nr.id_return, p.id_penalty
    FROM new_return nr
    JOIN penalties p ON p.penalty_type IN ('Повреждение обложки')
    RETURNING id_return
)
INSERT INTO return_categories (id_return, id_category)
SELECT nr.id_return, c.id_category
FROM new_return nr
JOIN categories c ON c.category_name IN ('Студенческая', 'Социальная');

WITH
new_loan AS (
    INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
    SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 12, CURRENT_DATE - 2, t.deposit_amount
    FROM book_copies bc
    JOIN books b ON bc.id_book = b.id_book
    JOIN tariffs t ON b.id_tariff = t.id_tariff
    JOIN readers r ON r.last_name = 'Кузнецова' AND r.first_name = 'Анна'
    WHERE bc.inventory_number = '13001'
    RETURNING id_loan
),
new_return AS (
    INSERT INTO book_returns (id_loan, actual_return_date)
    SELECT id_loan, CURRENT_DATE - 1
    FROM new_loan
    RETURNING id_return
)
INSERT INTO return_categories (id_return, id_category)
SELECT nr.id_return, c.id_category
FROM new_return nr
JOIN categories c ON c.category_name IN ('Постоянный клиент');

WITH
new_loan AS (
    INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
    SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 25, CURRENT_DATE - 10, t.deposit_amount
    FROM book_copies bc
    JOIN books b ON bc.id_book = b.id_book
    JOIN tariffs t ON b.id_tariff = t.id_tariff
    JOIN readers r ON r.last_name = 'Васильева' AND r.first_name = 'Екатерина'
    WHERE bc.inventory_number = '19001'
    RETURNING id_loan
),
new_return AS (
    INSERT INTO book_returns (id_loan, actual_return_date)
    SELECT id_loan, CURRENT_DATE - 8
    FROM new_loan
    RETURNING id_return
),
inserted_penalties AS (
    INSERT INTO return_penalties (id_return, id_penalty)
    SELECT nr.id_return, p.id_penalty
    FROM new_return nr
    JOIN penalties p ON p.penalty_type IN ('Просрочка возврата', 'Утеря инвентарной метки')
    RETURNING id_return
)
INSERT INTO return_categories (id_return, id_category)
SELECT nr.id_return, c.id_category
FROM new_return nr
JOIN categories c ON c.category_name IN ('Студенческая');

WITH
new_loan AS (
    INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
    SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 35, CURRENT_DATE - 21, t.deposit_amount
    FROM book_copies bc
    JOIN books b ON bc.id_book = b.id_book
    JOIN tariffs t ON b.id_tariff = t.id_tariff
    JOIN readers r ON r.last_name = 'Петров' AND r.first_name = 'Дмитрий'
    WHERE bc.inventory_number = '11001'
    RETURNING id_loan
),
new_return AS (
    INSERT INTO book_returns (id_loan, actual_return_date)
    SELECT id_loan, CURRENT_DATE - 20
    FROM new_loan
    RETURNING id_return
),
inserted_penalties AS (
    INSERT INTO return_penalties (id_return, id_penalty)
    SELECT nr.id_return, p.id_penalty
    FROM new_return nr
    JOIN penalties p ON p.penalty_type IN ('Загрязнение экземпляра')
    RETURNING id_return
)
INSERT INTO return_categories (id_return, id_category)
SELECT nr.id_return, c.id_category
FROM new_return nr
JOIN categories c ON c.category_name IN ('Пенсионная');

WITH
new_loan AS (
    INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
    SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 9, CURRENT_DATE - 1, t.deposit_amount
    FROM book_copies bc
    JOIN books b ON bc.id_book = b.id_book
    JOIN tariffs t ON b.id_tariff = t.id_tariff
    JOIN readers r ON r.last_name = 'Новиков' AND r.first_name = 'Максим'
    WHERE bc.inventory_number = '24001'
    RETURNING id_loan
),
new_return AS (
    INSERT INTO book_returns (id_loan, actual_return_date)
    SELECT id_loan, CURRENT_DATE - 1
    FROM new_loan
    RETURNING id_return
)
INSERT INTO return_categories (id_return, id_category)
SELECT nr.id_return, c.id_category
FROM new_return nr
JOIN categories c ON c.category_name IN ('Студенческая');

WITH
new_loan AS (
    INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
    SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 40, CURRENT_DATE - 25, t.deposit_amount
    FROM book_copies bc
    JOIN books b ON bc.id_book = b.id_book
    JOIN tariffs t ON b.id_tariff = t.id_tariff
    JOIN readers r ON r.last_name = 'Борисов' AND r.first_name = 'Леонид'
    WHERE bc.inventory_number = '01001'
    RETURNING id_loan
),
new_return AS (
    INSERT INTO book_returns (id_loan, actual_return_date)
    SELECT id_loan, CURRENT_DATE - 23
    FROM new_loan
    RETURNING id_return
),
inserted_penalties AS (
    INSERT INTO return_penalties (id_return, id_penalty)
    SELECT nr.id_return, p.id_penalty
    FROM new_return nr
    JOIN penalties p ON p.penalty_type IN ('Просрочка возврата', 'Повреждение страниц')
    RETURNING id_return
)
INSERT INTO return_categories (id_return, id_category)
SELECT nr.id_return, c.id_category
FROM new_return nr
JOIN categories c ON c.category_name IN ('Пенсионная');



-- ============================================================
-- Активные выдачи без возврата
-- Несколько читателей имеют больше одной книги на руках.
-- ============================================================

INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 0, CURRENT_DATE + 14, t.deposit_amount
FROM book_copies bc
JOIN books b ON bc.id_book = b.id_book
JOIN tariffs t ON b.id_tariff = t.id_tariff
JOIN readers r ON r.last_name = 'Смирнов' AND r.first_name = 'Илья'
WHERE bc.inventory_number = '03001';

INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 0, CURRENT_DATE + 21, t.deposit_amount
FROM book_copies bc
JOIN books b ON bc.id_book = b.id_book
JOIN tariffs t ON b.id_tariff = t.id_tariff
JOIN readers r ON r.last_name = 'Смирнов' AND r.first_name = 'Илья'
WHERE bc.inventory_number = '04001';

INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 0, CURRENT_DATE + 10, t.deposit_amount
FROM book_copies bc
JOIN books b ON bc.id_book = b.id_book
JOIN tariffs t ON b.id_tariff = t.id_tariff
JOIN readers r ON r.last_name = 'Федорова' AND r.first_name = 'Дарья'
WHERE bc.inventory_number = '21001';

INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 0, CURRENT_DATE + 14, t.deposit_amount
FROM book_copies bc
JOIN books b ON bc.id_book = b.id_book
JOIN tariffs t ON b.id_tariff = t.id_tariff
JOIN readers r ON r.last_name = 'Морозов' AND r.first_name = 'Роман'
WHERE bc.inventory_number = '25001';

INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 0, CURRENT_DATE + 12, t.deposit_amount
FROM book_copies bc
JOIN books b ON bc.id_book = b.id_book
JOIN tariffs t ON b.id_tariff = t.id_tariff
JOIN readers r ON r.last_name = 'Кузнецова' AND r.first_name = 'Анна'
WHERE bc.inventory_number = '12001';

INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 0, CURRENT_DATE + 7, t.deposit_amount
FROM book_copies bc
JOIN books b ON bc.id_book = b.id_book
JOIN tariffs t ON b.id_tariff = t.id_tariff
JOIN readers r ON r.last_name = 'Попов' AND r.first_name = 'Никита'
WHERE bc.inventory_number = '28001';

INSERT INTO book_loans (id_copy, id_reader, issue_date, planned_return_date, deposit_paid)
SELECT bc.id_copy, r.id_reader, CURRENT_DATE - 0, CURRENT_DATE + 14, t.deposit_amount
FROM book_copies bc
JOIN books b ON bc.id_book = b.id_book
JOIN tariffs t ON b.id_tariff = t.id_tariff
JOIN readers r ON r.last_name = 'Васильева' AND r.first_name = 'Екатерина'
WHERE bc.inventory_number = '06001';

COMMIT;

-- Контрольные запросы после заполнения.
-- Пользователи и роли:
SELECT u.login, r.role_name, u.is_protected
FROM users u
JOIN roles r ON u.id_role = r.id_role
ORDER BY u.id_user;

-- Количество объектов:
SELECT 'readers' AS table_name, COUNT(*) FROM readers
UNION ALL SELECT 'books', COUNT(*) FROM books
UNION ALL SELECT 'book_copies', COUNT(*) FROM book_copies
UNION ALL SELECT 'book_loans', COUNT(*) FROM book_loans
UNION ALL SELECT 'book_returns', COUNT(*) FROM book_returns;
