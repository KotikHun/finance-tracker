#pragma once

#include <string>
#include <vector>
#include "Transaction.h"

bool initDatabase(const std::string& dbPath);
bool insertTransaction(const std::string& dbPath, const Transaction& t);
bool loadTransactionsFromDb(const std::string& dbPath, std::vector<Transaction>& transactions, double& totalBalanseUSD, double usdToRubRate);

std::vector<CategorySummary> getExpenseSummaryByCategory(const std::string& dbPath);
