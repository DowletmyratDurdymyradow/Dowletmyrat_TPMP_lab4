PRAGMA foreign_keys = ON;

CREATE TABLE IF NOT EXISTS user (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    username TEXT UNIQUE NOT NULL,
    password TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS country (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT UNIQUE NOT NULL,
    capital TEXT NOT NULL,
    language TEXT NOT NULL,
    population INTEGER NOT NULL,
    area REAL NOT NULL,
    currency TEXT NOT NULL,
    head TEXT NOT NULL
);

CREATE TABLE IF NOT EXISTS region (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT NOT NULL,
    capital TEXT NOT NULL,
    population INTEGER NOT NULL,
    area REAL NOT NULL,
    country_id INTEGER NOT NULL,
    FOREIGN KEY(country_id) REFERENCES country(id) ON DELETE CASCADE
);

INSERT OR IGNORE INTO user(username, password)
VALUES ('admin', 'admin123');
