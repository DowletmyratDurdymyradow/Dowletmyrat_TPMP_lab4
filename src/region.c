#include "region.h"

#include <stdio.h>

int region_create(sqlite3* db, const Region* r) {
    const char* sql =
        "INSERT INTO region(name, capital, population, area, country_id) VALUES(?1, ?2, ?3, ?4, ?5);";

    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return SQLITE_ERROR;

    sqlite3_bind_text(stmt, 1, r->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, r->capital, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 3, r->population);
    sqlite3_bind_double(stmt, 4, r->area);
    sqlite3_bind_int(stmt, 5, r->country_id);

    int rc = sqlite3_step(stmt) == SQLITE_DONE ? SQLITE_OK : SQLITE_ERROR;
    if (rc != SQLITE_OK) fprintf(stderr, "Cannot add region: %s\n", sqlite3_errmsg(db));
    sqlite3_finalize(stmt);
    return rc;
}

int region_update(sqlite3* db, const Region* r) {
    const char* sql =
        "UPDATE region SET name=?1, capital=?2, population=?3, area=?4 WHERE id=?5;";

    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return SQLITE_ERROR;

    sqlite3_bind_text(stmt, 1, r->name, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, r->capital, -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 3, r->population);
    sqlite3_bind_double(stmt, 4, r->area);
    sqlite3_bind_int(stmt, 5, r->id);

    int rc = sqlite3_step(stmt) == SQLITE_DONE ? SQLITE_OK : SQLITE_ERROR;
    sqlite3_finalize(stmt);
    return rc;
}

int region_delete(sqlite3* db, int region_id) {
    const char* sql = "DELETE FROM region WHERE id = ?1;";
    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return SQLITE_ERROR;

    sqlite3_bind_int(stmt, 1, region_id);
    int rc = sqlite3_step(stmt) == SQLITE_DONE ? SQLITE_OK : SQLITE_ERROR;
    sqlite3_finalize(stmt);
    return rc;
}

int region_list_by_country(sqlite3* db, int country_id) {
    const char* sql =
        "SELECT id, name, capital, population, area FROM region WHERE country_id = ?1 ORDER BY id;";

    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return SQLITE_ERROR;

    sqlite3_bind_int(stmt, 1, country_id);
    printf("\n=== Regions for country_id=%d ===\n", country_id);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        printf("%d) %s | capital: %s | pop: %lld | area: %.2f\n",
               sqlite3_column_int(stmt, 0),
               sqlite3_column_text(stmt, 1),
               sqlite3_column_text(stmt, 2),
               sqlite3_column_int64(stmt, 3),
               sqlite3_column_double(stmt, 4));
    }

    sqlite3_finalize(stmt);
    return SQLITE_OK;
}

double region_avg_population(sqlite3* db, int country_id) {
    const char* sql = "SELECT AVG(population) FROM region WHERE country_id = ?1;";
    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1.0;

    sqlite3_bind_int(stmt, 1, country_id);
    double result = -1.0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        result = sqlite3_column_double(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return result;
}

long total_population_all_countries(sqlite3* db) {
    const char* sql = "SELECT COALESCE(SUM(population), 0) FROM country;";
    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) return -1;

    long total = -1;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        total = (long)sqlite3_column_int64(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return total;
}
