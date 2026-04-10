CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iincludes
LDFLAGS = -lsqlite3

SRC = src/main.c src/auth.c src/database.c src/country.c src/region.c
OBJ = $(SRC:src/%.c=build/%.o)
TARGET = bin/countryapp

all: $(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p bin
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build bin countries.db

.PHONY: all run clean
