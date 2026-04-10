#include "database.h"

#include <stdio.h>

sqlite3* db_open(const char* db_path) {
    sqlite3* db = NULL;
    if (sqlite3_open(db_path, &db) != SQLITE_OK) {
        fprintf(stderr, "Cannot open DB: %s\n", sqlite3_errmsg(db));
        return NULL;
    }
    return db;
}

void db_close(sqlite3* db) {
    if (db != NULL) {
        sqlite3_close(db);
    }
}

int db_exec(sqlite3* db, const char* sql) {
    char* err_msg = NULL;
    int rc = sqlite3_exec(db, sql, 0, 0, &err_msg);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "SQL error: %s\n", err_msg);
        sqlite3_free(err_msg);
    }
    return rc;
}

int db_init_schema(sqlite3* db) {
    const char* user_sql =
        "CREATE TABLE IF NOT EXISTS user ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "username TEXT UNIQUE NOT NULL,"
        "password TEXT NOT NULL"
        ");";

    const char* country_sql =
        "CREATE TABLE IF NOT EXISTS country ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT UNIQUE NOT NULL,"
        "capital TEXT NOT NULL,"
        "language TEXT NOT NULL,"
        "population INTEGER NOT NULL,"
        "area REAL NOT NULL,"
        "currency TEXT NOT NULL,"
        "head TEXT NOT NULL"
        ");";

    const char* region_sql =
        "CREATE TABLE IF NOT EXISTS region ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "capital TEXT NOT NULL,"
        "population INTEGER NOT NULL,"
        "area REAL NOT NULL,"
        "country_id INTEGER NOT NULL,"
        "FOREIGN KEY(country_id) REFERENCES country(id) ON DELETE CASCADE"
        ");";

    return db_exec(db, "PRAGMA foreign_keys = ON;") == SQLITE_OK &&
                   db_exec(db, user_sql) == SQLITE_OK &&
                   db_exec(db, country_sql) == SQLITE_OK &&
                   db_exec(db, region_sql) == SQLITE_OK
               ? SQLITE_OK
               : SQLITE_ERROR;
}

int db_seed_default_user(sqlite3* db) {
    const char* insert_sql =
        "INSERT OR IGNORE INTO user(username, password) VALUES('admin', 'admin123');";
    return db_exec(db, insert_sql);
}
