#ifndef COUNTRY_H
#define COUNTRY_H

#include <sqlite3.h>

typedef struct {
    int id;
    char name[100];
    char capital[100];
    char language[100];
    long population;
    double area;
    char currency[50];
    char head[100];
} Country;

int country_create(sqlite3* db, const Country* c);
int country_update(sqlite3* db, const Country* c);
int country_delete(sqlite3* db, int country_id);
int country_list(sqlite3* db);
int country_get_by_name(sqlite3* db, const char* country_name, int* out_country_id);

#endif
