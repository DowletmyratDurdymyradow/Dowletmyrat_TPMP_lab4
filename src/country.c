#include "country.h"

#include <stdio.h>

int country_create(sqlite3* db, const Country* c) {
    const char* sql =
        "INSERT INTO country(name, capital, language, population, area, currency, head) "
        "VALUES(?1, ?2, ?3, ?4, ?5, ?6, ?7);";

    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return SQLITE_ERROR;

    sqlite3_bind_text(stmt, 1, c->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, c->capital, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, c->language, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 4, c->population);
    sqlite3_bind_double(stmt, 5, c->area);
    sqlite3_bind_text(stmt, 6, c->currency, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 7, c->head, -1, SQLITE_TRANSIENT);

    int rc = sqlite3_step(stmt) == SQLITE_DONE ? SQLITE_OK : SQLITE_ERROR;
    if (rc != SQLITE_OK) fprintf(stderr, "Cannot add country: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc;
}

int country_update(sqlite3* db, const Country* c) {
    const char* sql =
        "UPDATE country SET capital=?1, language=?2, population=?3, area=?4, currency=?5, head=?6 "
        "WHERE id=?7;";

    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return SQLITE_ERROR;

    sqlite3_bind_text(stmt, 1, c->capital, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, c->language, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 3, c->population);
    sqlite3_bind_double(stmt, 4, c->area);
    sqlite3_bind_text(stmt, 5, c->currency, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, c->head, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 7, c->id);

    int rc = sqlite3_step(stmt) == SQLITE_DONE ? SQLITE_OK : SQLITE_ERROR;
    sqlite3_finalize(stmt);
    return rc;
}

int country_delete(sqlite3* db, int country_id) {
    const char* sql = "DELETE FROM country WHERE id = ?1;";
    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return SQLITE_ERROR;

    sqlite3_bind_int(stmt, 1, country_id);
    int rc = sqlite3_step(stmt) == SQLITE_DONE ? SQLITE_OK : SQLITE_ERROR;
    sqlite3_finalize(stmt);
    return rc;
}

int country_list(sqlite3* db) {
    const char* sql =
        "SELECT id, name, capital, language, population, area, currency, head FROM country ORDER BY id;";
    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return SQLITE_ERROR;

    printf("\n=== Countries ===\n");
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("%d) %s | capital: %s | lang: %s | pop: %lld | area: %.2f | cur: %s | head: %s\n",
               sqlite3_column_int(stmt, 0),
               sqlite3_column_text(stmt, 1),
               sqlite3_column_text(stmt, 2),
               sqlite3_column_text(stmt, 3),
               sqlite3_column_int64(stmt, 4),
               sqlite3_column_double(stmt, 5),
               sqlite3_column_text(stmt, 6),
               sqlite3_column_text(stmt, 7));
    }

    sqlite3_finalize(stmt);
    return SQLITE_OK;
}

int country_get_by_name(sqlite3* db, const char* country_name, int* out_country_id) {
    const char* sql = "SELECT id FROM country WHERE name = ?1;";
    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return SQLITE_ERROR;

    sqlite3_bind_text(stmt, 1, country_name, -1, SQLITE_TRANSIENT);
    int rc = SQLITE_ERROR;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        *out_country_id = sqlite3_column_int(stmt, 0);
        rc = SQLITE_OK;
    }

    sqlite3_finalize(stmt);
    return rc;
}
