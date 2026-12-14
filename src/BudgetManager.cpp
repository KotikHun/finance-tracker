#include "BudgetManager.h"
#include "Storage.h"
#include "Database.h"


BudgetManager::BudgetManager(const std::string& filename) : filename_(filename) {
    loadTransactions( transaction_, totalBalanceUSD_, usdToRubRate_, filename_);
}

void BudgetManager::addTransaction(const std::string& type,
                   const std::string& category,
                   const std::string& currency,
                   double amount) {
    Transaction t;
    t.type = type;
    t.category = category;
    t.currency = currency;
    t.amount = amount;

    transaction_.push_back(t);
    applyTransactionToBalance(t, totalBalanceUSD_, usdToRubRate_);
    saveTransactions(transaction_, filename_);

    insertTransaction("finance.db", t);
}

void BudgetManager::setExchangeRate(double newRate) {
    usdToRubRate_ = newRate;
    totalBalanceUSD_ = 0.0;

    for (const Transaction& item : transaction_)
    {
        applyTransactionToBalance( item,  totalBalanceUSD_, usdToRubRate_);
    }

}

double BudgetManager::getBalanceRUB() const {
    return totalBalanceUSD_ * usdToRubRate_ ;
}
double BudgetManager::getBalanceUSD() const {
    return totalBalanceUSD_;
}
double BudgetManager::getExchangeRate() const{
    return usdToRubRate_;
}
const std::vector<Transaction>& BudgetManager::getTransaction() const{
    return transaction_;
}