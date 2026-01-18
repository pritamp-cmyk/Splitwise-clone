-- =========================
-- USERS
-- =========================
CREATE TABLE users (
    user_id SERIAL PRIMARY KEY,
    name TEXT NOT NULL,
    email TEXT UNIQUE NOT NULL
);

-- =========================
-- GROUPS
-- =========================
CREATE TABLE groups (
    group_id SERIAL PRIMARY KEY,
    name TEXT NOT NULL
);

-- =========================
-- GROUP MEMBERS
-- (id column REQUIRED because code uses RETURNING id)
-- =========================
CREATE TABLE group_members (
    id SERIAL UNIQUE,
    group_id INT NOT NULL,
    user_id INT NOT NULL,
    PRIMARY KEY (group_id, user_id),
    FOREIGN KEY (group_id) REFERENCES groups(group_id) ON DELETE CASCADE,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE
);

-- =========================
-- EXPENSES
-- =========================
CREATE TABLE expenses (
    expense_id SERIAL PRIMARY KEY,
    group_id INT NOT NULL,
    paid_by INT NOT NULL,
    amount INT NOT NULL,
    description TEXT,
    FOREIGN KEY (group_id) REFERENCES groups(group_id) ON DELETE CASCADE,
    FOREIGN KEY (paid_by) REFERENCES users(user_id)
);

-- =========================
-- EXPENSE SPLITS
-- =========================
CREATE TABLE expense_splits (
    expense_id INT NOT NULL,
    user_id INT NOT NULL,
    amount INT NOT NULL,
    PRIMARY KEY (expense_id, user_id),
    FOREIGN KEY (expense_id) REFERENCES expenses(expense_id) ON DELETE CASCADE,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE
);

-- =========================
-- BALANCES
-- =========================
CREATE TABLE balances (
    from_user INT NOT NULL,
    to_user INT NOT NULL,
    group_id INT NOT NULL,
    amount INT NOT NULL,
    PRIMARY KEY (from_user, to_user, group_id),
    FOREIGN KEY (from_user) REFERENCES users(user_id),
    FOREIGN KEY (to_user) REFERENCES users(user_id),
    FOREIGN KEY (group_id) REFERENCES groups(group_id)
);
