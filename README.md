# Лабораторная работа 4 — CountryApp (SQLite, C, UML)

Проект реализует консольное приложение `CountryApp` с авторизацией, CRUD для стран и регионов, и SQL-запросами по заданию.

## Что сделано по шагам из ЛР4

### 1) Проектирование БД
Реализованы таблицы:
- `user(id, username, password)`
- `country(id, name, capital, language, population, area, currency, head)`
- `region(id, name, capital, population, area, country_id)` с `FOREIGN KEY ... ON DELETE CASCADE`

Схема создается автоматически при старте в `countries.db`.

### 2) Спецификация UML
В этом репозитории для кода есть уже структура, соответствующая UML-модели:
- сущности: `Country`, `Region`
- контроллерная логика: меню в `main.c`
- БД-слой: `database.c`
- аутентификация: `auth.c`

Диаграммы (Use Case, Class, Activity, Sequence, Deployment) нужно приложить в wiki/отчет в формате PNG.

### 3) Разработка приложения
Реализованы:
- вход пользователя (логин/пароль)
- CRUD стран
- CRUD регионов
- SELECT-запросы:
  - список регионов указанной страны
  - среднее население регионов страны
  - сумма населения по всем странам

Дефолтный пользователь:
- `admin / admin123`

---

## Инструкция ДЛЯ WINDOWS (не Mac)

## Шаг 0. Установить инструменты

Установи:
1. **Git for Windows**
2. **MSYS2** (рекомендуется для gcc + make + sqlite3 dev)
3. (Опционально) **DB Browser for SQLite** для визуальной проверки БД

## Шаг 1. Принять classroom assignment и клонировать репозиторий

```bash
git clone <URL_ТВОЕГО_РЕПОЗИТОРИЯ>
cd Dowletmyrat_TPMP_lab4
```

## Шаг 2. Поставить компилятор и sqlite в MSYS2
Открой **MSYS2 UCRT64** и выполни:

```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-sqlite3
```

## Шаг 3. Собрать проект

```bash
make
```

Ожидаемый результат: появится `bin/countryapp.exe` (или `bin/countryapp` в MSYS).

## Шаг 4. Запустить

```bash
make run
```

Введи:
- Username: `admin`
- Password: `admin123`

## Шаг 5. Пройти демонстрацию, как требует задание

1. Добавь страну (минимум Беларусь и Китай).
2. Для одной страны добавь 3 региона/области.
3. Покажи удаление страны и/или региона (DELETE).
4. Выполни SELECT:
   - список регионов по стране
   - среднее население регионов страны
   - сумма населения по всем странам

## Шаг 6. Оформить wiki и отчет
В wiki добавь:
- Главная страница
- Глоссарий
- Функциональные требования
- Спецификация проекта (диаграммы UML)
- Доп. спецификация (нефункциональные требования)
- Схема БД + ссылка на `.sql`
- Ссылка на презентацию

## Шаг 7. Ветки, коммиты, merge (обязательно по ЛР)
Пример:

```bash
git checkout -b feature/db
# изменения
git add .
git commit -m "Add sqlite schema and DB layer"
git checkout main
git merge feature/db
```

Повтори для `feature/auth`, `feature/crud-country`, `feature/crud-region`, `feature/docs`.

---

## Быстрая проверка через sqlite3 CLI

```bash
sqlite3 countries.db
.tables
SELECT * FROM country;
SELECT * FROM region;
```

---

## Структура проекта

```text
project/
├── bin/
├── build/
├── includes/
│   ├── auth.h
│   ├── database.h
│   ├── country.h
│   └── region.h
├── src/
│   ├── main.c
│   ├── auth.c
│   ├── database.c
│   ├── country.c
│   └── region.c
└── Makefile
```
