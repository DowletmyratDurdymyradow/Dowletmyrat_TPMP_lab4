#ifndef REGION_H
#define REGION_H

#include <sqlite3.h>

typedef struct {
    int id;
    char name[100];
    char capital[100];
    long population;
    double area;
    int country_id;
} Region;

int region_create(sqlite3* db, const Region* r);
int region_update(sqlite3* db, const Region* r);
int region_delete(sqlite3* db, int region_id);
int region_list_by_country(sqlite3* db, int country_id);

double region_avg_population(sqlite3* db, int country_id);
long total_population_all_countries(sqlite3* db);

#endif
