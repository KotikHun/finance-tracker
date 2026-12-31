#include <iostream>

#include "Database.h"
#include "sqlite3.h"

bool initDatabase(const std::string& dbPath) {

    sqlite3* db = nullptr;
    int rc = sqlite3_open(dbPath.c_str(), &db);

    if ( rc != SQLITE_OK) {
        std::cout << sqlite3_errmsg(db);
        if ( db != nullptr) {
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
    if (sqlite3_open(dbPath.c_str(), &db) != SQLITE_OK) {
        std::cout << "Open error: " << sqlite3_errmsg(db) << std::endl;
        if (db != nullptr) {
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

bool loadTransactionsFromDb(const std::string& dbPath, std::vector<Transaction>& transactions, double& totalBalanceUSD, double usdToRubRate) {
    sqlite3* db = nullptr;

    if (sqlite3_open(dbPath.c_str(), &db ) != SQLITE_OK) {
        std::cout << sqlite3_errmsg(db);
        if (db != nullptr) {
            sqlite3_close(db);
        }
        return false;
    }
    const char* sql = "SELECT type, category, currency, amount FROM transactions ORDER BY id ASC";
    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Prepare error: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        return false;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Transaction t;
        const unsigned char* types = sqlite3_column_text(stmt, 0);
        t.type = types ? reinterpret_cast<const char*>(types) : "";
        const unsigned char* categories = sqlite3_column_text(stmt, 1);
        t.category = categories ? reinterpret_cast<const char*>(categories) : "";
        const unsigned char* currencies = sqlite3_column_text(stmt, 2);
        t.currency = currencies ? reinterpret_cast<const char*>(currencies) : "";
        t.amount = sqlite3_column_double(stmt, 3);

        transactions.push_back(t);

        applyTransactionToBalance(t, totalBalanceUSD, usdToRubRate);
    }

    sqlite3_finalize(stmt); // выкидываем бланк
    sqlite3_close(db); // закрываем базу

    return true;
}

std::vector<CategorySummary> getExpenseSummaryByCategory(const std::string& dbPath) {
    std::vector<CategorySummary> summary;

    sqlite3* db = nullptr;
    int rc = sqlite3_open(dbPath.c_str(), &db);

    if (rc != SQLITE_OK) {
        std::cout << sqlite3_errmsg(db);
        if (db != nullptr) {
            sqlite3_close(db);
        }
        return summary;
    }

    const char* sql =
        "SELECT category, currency, SUM(amount) AS total "
        "FROM transactions "
        "WHERE type = 'expense' "
        "GROUP BY category, currency "
        "ORDER BY total DESC;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cout << "Prepare error: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        return summary;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        CategorySummary item;
        const unsigned char* categories = sqlite3_column_text(stmt, 0);
        item.category = categories ? reinterpret_cast<const char*>(categories) : "";
        const unsigned char* currencies = sqlite3_column_text(stmt, 1);
        item.currency = currencies ? reinterpret_cast<const char*>(currencies) : "";
        item.total = sqlite3_column_double(stmt, 2);

        summary.push_back(item);
    }

    sqlite3_finalize(stmt); // выкидываем бланк
    sqlite3_close(db); // закрываем базу

    return summary;
}