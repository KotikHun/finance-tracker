#include <iostream>

#include "Database.h"
#include "sqlite3.h"

bool initDatabase(const std::string& dbPath) {

    sqlite3* db = nullptr;
    int rc = sqlite3_open(dbPath.c_str(), &db);

    if ( rc != SQLITE_OK){
        std::cout << sqlite3_errmsg(db);
        if ( db != nullptr){
            sqlite3_close(db);
        }
        return false;
    }

    char* errMsg = nullptr;

    const char* sql =
        "CREATE TABLE IF NOT EXISTS transactions ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "type TEXT NOT NULL,"
    "category TEXT NOT NULL,"
    "currency TEXT NOT NULL,"
    "amount REAL NOT NULL"
    ");";


    if (sqlite3_exec(db, sql, nullptr, nullptr, &errMsg) != SQLITE_OK) {
    std::cout << "SQL error: " << errMsg << std::endl;
    sqlite3_free(errMsg);
    sqlite3_close(db);
    return false;
    }
    sqlite3_close(db);
    return true;
}

bool insertTransaction(const std::string& dbPath, const Transaction& t)
{
    sqlite3* db = nullptr; //пустой брелок для ключа от базы
    if (sqlite3_open(dbPath.c_str(), &db) != SQLITE_OK){
        std::cout << "Open error: " << sqlite3_errmsg(db) << std::endl;
        if (db != nullptr){
            sqlite3_close(db);
        }
        return false;
    }

    const char* sql = "INSERT INTO transactions (type, category, currency, amount) VALUES (?, ?, ?, ?)";
    sqlite3_stmt* stmt = nullptr; //указатель на будущий заполняемый бланк

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Prepare error: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        return false;
    }

    sqlite3_bind_text(stmt, 1, t.type.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, t.category.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, t.currency.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, t.amount);

    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::cout << "Insert error: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_finalize(stmt); // выкидываем бланк
        sqlite3_close(db); // закрываем базу
        return false;
    }

    sqlite3_finalize(stmt); // выкидываем бланк
    sqlite3_close(db); // закрываем базу

    return true;
}
