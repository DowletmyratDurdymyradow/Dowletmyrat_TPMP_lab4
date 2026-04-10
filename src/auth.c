#include "auth.h"

#include <stdio.h>

int authenticate(sqlite3* db, const char* username, const char* password) {
    const char* sql =
        "SELECT COUNT(1) FROM user WHERE username = ?1 AND password = ?2;";

    sqlite3_stmt* stmt = NULL;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
        fprintf(stderr, "Auth prepare failed: %s\n", sqlite3_errmsg(db));
        return 0;
    }

    sqlite3_bind_text(stmt, 1, username, -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password, -1, SQLITE_TRANSIENT);

    int ok = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        ok = sqlite3_column_int(stmt, 0) > 0;
    }

    sqlite3_finalize(stmt);
    return ok;
}
