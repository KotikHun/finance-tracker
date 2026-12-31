#pragma once

#include <string>

struct Transaction {
    std::string type; // "income" or "expense"
    std::string category; // "Food" , "Salary" and ather
    std::string currency;
    double amount = 0.0; // sum transaction
};

struct CategorySummary {
    std::string category;
    std::string currency;
    double total = 0.0;
};

void applyTransactionToBalance(const Transaction& t, double& totalBalanceUSD, double usdToRubRate);