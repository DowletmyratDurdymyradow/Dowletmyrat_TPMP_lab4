#ifndef DATABASE_H
#define DATABASE_H

#include <sqlite3.h>

sqlite3* db_open(const char* db_path);
void db_close(sqlite3* db);
int db_init_schema(sqlite3* db);
int db_seed_default_user(sqlite3* db);
int db_exec(sqlite3* db, const char* sql);

#endif
