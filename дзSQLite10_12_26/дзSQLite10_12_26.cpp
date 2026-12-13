#include <iostream>
#include "squlite/sqlite3.h"

bool TryExecuteSQL(sqlite3* db, const char* sql)
{
    int result = sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
    if (result != SQLITE_OK)
    {
        std::cout << "Возникла ошибка во время выполнения SQL-команды!" << std::endl;
        return false;
    }
    return true;
}
int create(sqlite3* db)
{
    std::string name;
    int old;
    sqlite3_stmt* patrick = nullptr;
    const char* sql = "INSERT INTO students (name, old) VALUES (?, ?)";
    int result = sqlite3_prepare_v2(db, sql, -1, &patrick, nullptr);
    std::cout << "Введите имя студента \n";
    if (!(std::cin >> name))
    {
        std::cout << "Ошибка безимяным человек не может быть\n";
        return 1;
    }

    std::cout << "Введите возраст студента \n";
    std::cin >> old;
    if (old < 0 || old > 100) 
    {
        std::cout << "Ошибка ваш человек умер или не родился пока что\n";
        return 1;
    }
    result = sqlite3_bind_text(patrick, 1, name.c_str(), -1, SQLITE_TRANSIENT); 
    if (result != SQLITE_OK)
    {
        sqlite3_finalize(patrick);
        std::cout << "Возникла ошибка во время выполнения SQL-команды!" << std::endl;
        return 1;
    }

    result = sqlite3_bind_int(patrick, 2, old); 
    if (result != SQLITE_OK)
    {
        sqlite3_finalize(patrick);
        std::cout << "Возникла ошибка во время выполнения SQL-команды!" << std::endl;
        return 1;
    }
    result = sqlite3_step(patrick);
    if (result != SQLITE_DONE)
    {
        sqlite3_finalize(patrick);
        std::cout << "Возникла ошибка во время выполнения SQL-команды!" << std::endl;
        return 1;
    }
    return 0;
}

int main()
{
    setlocale(LC_ALL, "Ru");


    sqlite3* db = nullptr;

    int result = sqlite3_open("students.db", &db);
    if (result != SQLITE_OK)
    {
        std::cout << "Возникла ошибка! Ты олух..." << std::endl;
        sqlite3_close(db);
        return 0;
    }
    std::cout << "БД открыта!\n" << std::endl;

    const char* sql =
        "CREATE TABLE if not exists students ("
        "id INTEGER PRIMARY KEY,"
        "name TEXT NOT NULL,"
        "old INTEGER NOT NULL);";
    char* aboba = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &aboba) != SQLITE_OK) {
        std::cerr << (aboba ? sql : "ошибка создания таблицы\n");
        sqlite3_close(db);
        return 1;
    }
    if (aboba) sqlite3_free(aboba);

    std::cout << "================================Добавление студента================================\n\n\n";
    if (create(db) == 0) 
    {
        std::cout << "Готово\n";
    }
    else 
    {
        std::cout << "Ошибка при добавлении студента\n";
    }
    sqlite3_close(db);
}