#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "auth.h"
#include "country.h"
#include "database.h"
#include "region.h"

static void read_line(char* buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
}

static long read_long(const char* prompt) {
    char line[128];
    printf("%s", prompt);
    read_line(line, sizeof(line));
    return atol(line);
}

static double read_double(const char* prompt) {
    char line[128];
    printf("%s", prompt);
    read_line(line, sizeof(line));
    return atof(line);
}

static void menu(void) {
    printf("\n===== CountryApp Menu =====\n");
    printf("1. Add country\n");
    printf("2. List countries\n");
    printf("3. Update country\n");
    printf("4. Delete country\n");
    printf("5. Add region\n");
    printf("6. List regions by country\n");
    printf("7. Update region\n");
    printf("8. Delete region\n");
    printf("9. Avg region population for country\n");
    printf("10. Sum population of all countries\n");
    printf("0. Exit\n");
}

int main(void) {
    sqlite3* db = db_open("countries.db");
    if (!db) return 1;

    if (db_init_schema(db) != SQLITE_OK || db_seed_default_user(db) != SQLITE_OK) {
        db_close(db);
        return 1;
    }

    char username[64], password[64];
    printf("Username: ");
    read_line(username, sizeof(username));
    printf("Password: ");
    read_line(password, sizeof(password));

    if (!authenticate(db, username, password)) {
        printf("Login failed.\n");
        db_close(db);
        return 1;
    }

    printf("Login successful.\n");

    int choice = -1;
    while (choice != 0) {
        menu();
        choice = (int)read_long("Choose: ");

        if (choice == 1) {
            Country c = {0};
            printf("Name: "); read_line(c.name, sizeof(c.name));
            printf("Capital: "); read_line(c.capital, sizeof(c.capital));
            printf("Language: "); read_line(c.language, sizeof(c.language));
            c.population = read_long("Population: ");
            c.area = read_double("Area: ");
            printf("Currency: "); read_line(c.currency, sizeof(c.currency));
            printf("Head of country: "); read_line(c.head, sizeof(c.head));
            printf(country_create(db, &c) == SQLITE_OK ? "Country added.\n" : "Add failed.\n");
        } else if (choice == 2) {
            country_list(db);
        } else if (choice == 3) {
            Country c = {0};
            c.id = (int)read_long("Country ID to update: ");
            printf("New capital: "); read_line(c.capital, sizeof(c.capital));
            printf("New language: "); read_line(c.language, sizeof(c.language));
            c.population = read_long("New population: ");
            c.area = read_double("New area: ");
            printf("New currency: "); read_line(c.currency, sizeof(c.currency));
            printf("New head: "); read_line(c.head, sizeof(c.head));
            printf(country_update(db, &c) == SQLITE_OK ? "Country updated.\n" : "Update failed.\n");
        } else if (choice == 4) {
            int id = (int)read_long("Country ID to delete: ");
            printf(country_delete(db, id) == SQLITE_OK ? "Country deleted.\n" : "Delete failed.\n");
        } else if (choice == 5) {
            Region r = {0};
            printf("Region name: "); read_line(r.name, sizeof(r.name));
            printf("Region capital: "); read_line(r.capital, sizeof(r.capital));
            r.population = read_long("Region population: ");
            r.area = read_double("Region area: ");
            r.country_id = (int)read_long("Country ID: ");
            printf(region_create(db, &r) == SQLITE_OK ? "Region added.\n" : "Add failed.\n");
        } else if (choice == 6) {
            int country_id = (int)read_long("Country ID: ");
            region_list_by_country(db, country_id);
        } else if (choice == 7) {
            Region r = {0};
            r.id = (int)read_long("Region ID to update: ");
            printf("New name: "); read_line(r.name, sizeof(r.name));
            printf("New capital: "); read_line(r.capital, sizeof(r.capital));
            r.population = read_long("New population: ");
            r.area = read_double("New area: ");
            printf(region_update(db, &r) == SQLITE_OK ? "Region updated.\n" : "Update failed.\n");
        } else if (choice == 8) {
            int id = (int)read_long("Region ID to delete: ");
            printf(region_delete(db, id) == SQLITE_OK ? "Region deleted.\n" : "Delete failed.\n");
        } else if (choice == 9) {
            int country_id = (int)read_long("Country ID: ");
            double avg = region_avg_population(db, country_id);
            printf("Average population by region: %.2f\n", avg);
        } else if (choice == 10) {
            printf("Total population of all countries: %ld\n", total_population_all_countries(db));
        }
    }

    db_close(db);
    return 0;
}
