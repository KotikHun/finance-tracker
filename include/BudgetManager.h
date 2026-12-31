#pragma once

#include <string>
#include <vector>
#include "Transaction.h"

class BudgetManager {
private:
    std::vector<Transaction> transaction_;
    double totalBalanceUSD_ = 0.0;
    double usdToRubRate_ = 90.0;
    std::string filename_ = "transactions.csv";
public:
    BudgetManager(const std::string& filename);
    void addTransaction(const std::string& type,
                   const std::string& category,
                   const std::string& currency,
                   double amount);
    void setExchangeRate(double newRate);

    double getBalanceRUB() const;
    double getBalanceUSD() const;
    double getExchangeRate() const;
    const std::vector<Transaction>& getTransaction() const;

    [[nodiscard]] std::vector<CategorySummary> getExpenseSummary() const;
};