DROP TABLE IF EXISTS return_categories CASCADE;
DROP TABLE IF EXISTS return_penalties CASCADE;
DROP TABLE IF EXISTS penalties CASCADE;
DROP TABLE IF EXISTS book_returns CASCADE;
DROP TABLE IF EXISTS book_loans CASCADE;
DROP TABLE IF EXISTS book_copies CASCADE;
DROP TABLE IF EXISTS books CASCADE;
DROP TABLE IF EXISTS tariffs CASCADE;
DROP TABLE IF EXISTS reader_categories CASCADE;
DROP TABLE IF EXISTS categories CASCADE;
DROP TABLE IF EXISTS readers CASCADE;
DROP TABLE IF EXISTS users CASCADE;
DROP TABLE IF EXISTS roles CASCADE;

DROP FUNCTION IF EXISTS check_copy_available_before_loan() CASCADE;
DROP FUNCTION IF EXISTS set_copy_status_after_loan() CASCADE;
DROP FUNCTION IF EXISTS check_return_date() CASCADE;
DROP FUNCTION IF EXISTS set_copy_status_after_return() CASCADE;
DROP FUNCTION IF EXISTS protect_super_admin_user() CASCADE;

-- ============================================================
-- Справочники ролей и учетные записи пользователей
-- ============================================================

CREATE TABLE roles (
    id_role INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    role_name VARCHAR(50) NOT NULL UNIQUE,
    permissions TEXT NOT NULL,

    CHECK (btrim(role_name) <> ''),
    CHECK (btrim(permissions) <> '')
);

CREATE TABLE users (
    id_user INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    id_role INTEGER NOT NULL,
    login VARCHAR(50) NOT NULL UNIQUE,
    password_hash TEXT NOT NULL,
    is_protected BOOLEAN NOT NULL DEFAULT FALSE,

    FOREIGN KEY (id_role) REFERENCES roles(id_role)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    CHECK (login ~ '^[A-Za-z0-9_]{3,50}$'),
    CHECK (length(password_hash) >= 32)
);

-- ============================================================
-- Читатели и категории скидок
-- ============================================================

CREATE TABLE readers (
    id_reader INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    last_name VARCHAR(80) NOT NULL,
    first_name VARCHAR(80) NOT NULL,
    middle_name VARCHAR(80),
    address TEXT NOT NULL,
    phone VARCHAR(15) NOT NULL,

    CHECK (last_name ~ '^[A-Za-zА-Яа-яЁё -]+$'),
    CHECK (first_name ~ '^[A-Za-zА-Яа-яЁё -]+$'),
    CHECK (middle_name IS NULL OR middle_name ~ '^[A-Za-zА-Яа-яЁё -]+$'),
    CHECK (btrim(last_name) <> ''),
    CHECK (btrim(first_name) <> ''),
    CHECK (btrim(address) <> ''),
    CHECK (phone ~ '^[0-9]{10,15}$')
);

CREATE TABLE categories (
    id_category INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    category_name VARCHAR(80) NOT NULL UNIQUE,
    category_description TEXT,
    discount_percent NUMERIC(5,2) NOT NULL,

    CHECK (btrim(category_name) <> ''),
    CHECK (discount_percent >= 0 AND discount_percent <= 100)
);

CREATE TABLE reader_categories (
    id_reader INTEGER NOT NULL,
    id_category INTEGER NOT NULL,

    PRIMARY KEY (id_reader, id_category),

    FOREIGN KEY (id_reader) REFERENCES readers(id_reader)
        ON UPDATE CASCADE
        ON DELETE CASCADE,

    FOREIGN KEY (id_category) REFERENCES categories(id_category)
        ON UPDATE CASCADE
        ON DELETE CASCADE
);

-- ============================================================
-- Тарифы, книги и экземпляры
-- ============================================================

CREATE TABLE tariffs (
    id_tariff INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    tariff_name VARCHAR(80) NOT NULL UNIQUE,
    deposit_amount NUMERIC(10,2) NOT NULL,
    min_cost NUMERIC(10,2) NOT NULL,
    cost_per_day NUMERIC(10,2) NOT NULL,
    value_category VARCHAR(80) NOT NULL UNIQUE,

    CHECK (btrim(tariff_name) <> ''),
    CHECK (deposit_amount >= 0),
    CHECK (min_cost >= 0),
    CHECK (cost_per_day > 0),
    CHECK (btrim(value_category) <> '')
);

CREATE TABLE books (
    id_book INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    id_tariff INTEGER NOT NULL,
    title VARCHAR(200) NOT NULL,
    author VARCHAR(150) NOT NULL,
    genre VARCHAR(80) NOT NULL,

    FOREIGN KEY (id_tariff) REFERENCES tariffs(id_tariff)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    UNIQUE (title, author),

    CHECK (btrim(title) <> ''),
    CHECK (btrim(author) <> ''),
    CHECK (btrim(genre) <> '')
);

CREATE TABLE book_copies (
    id_copy INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    id_book INTEGER NOT NULL,
    inventory_number VARCHAR(20) NOT NULL UNIQUE,
    copy_status VARCHAR(30) NOT NULL,
    copy_condition VARCHAR(30) NOT NULL,

    FOREIGN KEY (id_book) REFERENCES books(id_book)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    CHECK (inventory_number ~ '^[0-9]{1,20}$'),
    CHECK (copy_status IN ('доступен', 'выдан', 'списан', 'утерян')),
    CHECK (copy_condition IN ('отличное', 'хорошее', 'удовлетворительное', 'повреждено'))
);

-- ============================================================
-- Выдачи и возвраты
-- ============================================================

CREATE TABLE book_loans (
    id_loan INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    id_copy INTEGER NOT NULL,
    id_reader INTEGER NOT NULL,
    issue_date DATE NOT NULL,
    planned_return_date DATE NOT NULL,
    deposit_paid NUMERIC(10,2) NOT NULL,

    FOREIGN KEY (id_copy) REFERENCES book_copies(id_copy)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    FOREIGN KEY (id_reader) REFERENCES readers(id_reader)
        ON UPDATE CASCADE
        ON DELETE RESTRICT,

    CHECK (planned_return_date >= issue_date),
    CHECK (deposit_paid >= 0)
);

CREATE TABLE book_returns (
    id_return INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    id_loan INTEGER NOT NULL UNIQUE,
    actual_return_date DATE NOT NULL,

    FOREIGN KEY (id_loan) REFERENCES book_loans(id_loan)
        ON UPDATE CASCADE
        ON DELETE RESTRICT
);

-- ============================================================
-- Штрафы и связи возвратов со штрафами/категориями
-- ============================================================

CREATE TABLE penalties (
    id_penalty INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    penalty_type VARCHAR(80) NOT NULL UNIQUE,
    amount NUMERIC(10,2) NOT NULL,
    penalty_description TEXT,

    CHECK (btrim(penalty_type) <> ''),
    CHECK (amount >= 0)
);

CREATE TABLE return_penalties (
    id_return INTEGER NOT NULL,
    id_penalty INTEGER NOT NULL,

    PRIMARY KEY (id_return, id_penalty),

    FOREIGN KEY (id_return) REFERENCES book_returns(id_return)
        ON UPDATE CASCADE
        ON DELETE CASCADE,

    FOREIGN KEY (id_penalty) REFERENCES penalties(id_penalty)
        ON UPDATE CASCADE
        ON DELETE RESTRICT
);

CREATE TABLE return_categories (
    id_return INTEGER NOT NULL,
    id_category INTEGER NOT NULL,

    PRIMARY KEY (id_return, id_category),

    FOREIGN KEY (id_return) REFERENCES book_returns(id_return)
        ON UPDATE CASCADE
        ON DELETE CASCADE,

    FOREIGN KEY (id_category) REFERENCES categories(id_category)
        ON UPDATE CASCADE
        ON DELETE RESTRICT
);

-- ============================================================
-- Индексы для поиска в интерфейсе
-- ============================================================

CREATE INDEX idx_readers_name_phone ON readers(last_name, first_name, phone);
CREATE INDEX idx_books_title_author ON books(title, author);
CREATE INDEX idx_book_copies_status ON book_copies(copy_status);
CREATE INDEX idx_book_loans_reader ON book_loans(id_reader);
CREATE INDEX idx_book_returns_date ON book_returns(actual_return_date);

-- ============================================================
-- Триггеры бизнес-логики
-- ============================================================

CREATE OR REPLACE FUNCTION check_copy_available_before_loan()
RETURNS TRIGGER AS $$
DECLARE
    current_status VARCHAR(30);
BEGIN
    SELECT copy_status
    INTO current_status
    FROM book_copies
    WHERE id_copy = NEW.id_copy;

    IF current_status IS NULL THEN
        RAISE EXCEPTION 'Экземпляр с id_copy = % не найден', NEW.id_copy;
    END IF;

    IF current_status <> 'доступен' THEN
        RAISE EXCEPTION 'Экземпляр с id_copy = % недоступен для выдачи. Текущий статус: %',
            NEW.id_copy, current_status;
    END IF;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_check_copy_available_before_loan
BEFORE INSERT ON book_loans
FOR EACH ROW
EXECUTE FUNCTION check_copy_available_before_loan();

CREATE OR REPLACE FUNCTION set_copy_status_after_loan()
RETURNS TRIGGER AS $$
BEGIN
    UPDATE book_copies
    SET copy_status = 'выдан'
    WHERE id_copy = NEW.id_copy;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_set_copy_status_after_loan
AFTER INSERT ON book_loans
FOR EACH ROW
EXECUTE FUNCTION set_copy_status_after_loan();

CREATE OR REPLACE FUNCTION check_return_date()
RETURNS TRIGGER AS $$
DECLARE
    loan_issue_date DATE;
BEGIN
    SELECT issue_date
    INTO loan_issue_date
    FROM book_loans
    WHERE id_loan = NEW.id_loan;

    IF loan_issue_date IS NULL THEN
        RAISE EXCEPTION 'Выдача с id_loan = % не найдена', NEW.id_loan;
    END IF;

    IF NEW.actual_return_date < loan_issue_date THEN
        RAISE EXCEPTION 'Дата возврата (%) не может быть раньше даты выдачи (%)',
            NEW.actual_return_date, loan_issue_date;
    END IF;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_check_return_date
BEFORE INSERT OR UPDATE ON book_returns
FOR EACH ROW
EXECUTE FUNCTION check_return_date();

CREATE OR REPLACE FUNCTION set_copy_status_after_return()
RETURNS TRIGGER AS $$
DECLARE
    returned_copy_id INTEGER;
BEGIN
    SELECT id_copy
    INTO returned_copy_id
    FROM book_loans
    WHERE id_loan = NEW.id_loan;

    UPDATE book_copies
    SET copy_status = 'доступен'
    WHERE id_copy = returned_copy_id
      AND copy_status = 'выдан';

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_set_copy_status_after_return
AFTER INSERT ON book_returns
FOR EACH ROW
EXECUTE FUNCTION set_copy_status_after_return();

CREATE OR REPLACE FUNCTION protect_super_admin_user()
RETURNS TRIGGER AS $$
BEGIN
    IF TG_OP = 'DELETE' THEN
        IF OLD.is_protected THEN
            RAISE EXCEPTION 'Защищенного администратора нельзя удалить';
        END IF;
        RETURN OLD;
    END IF;

    IF TG_OP = 'UPDATE' THEN
        IF OLD.is_protected AND NEW.id_role <> OLD.id_role THEN
            RAISE EXCEPTION 'Защищенному администратору нельзя изменить роль';
        END IF;

        IF OLD.is_protected AND NEW.is_protected = FALSE THEN
            RAISE EXCEPTION 'Нельзя снять защиту с первичного администратора';
        END IF;

        RETURN NEW;
    END IF;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_protect_super_admin_user
BEFORE UPDATE OR DELETE ON users
FOR EACH ROW
EXECUTE FUNCTION protect_super_admin_user();
