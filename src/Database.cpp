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