#include "Transaction.h"

void applyTransactionToBalance(const Transaction& t, double& totalBalanceUSD, double usdToRubRate) {
    // 1. Переводим сумму операции в базовую валюту (USD)
    double amountInUSD = 0.0;
    if (t.currency == "USD") {
        amountInUSD = t.amount;
    } else if (t.currency == "RUB") {
        amountInUSD = t.amount / usdToRubRate;
    }

    // 2. Прибавляем или вычитаем из единого баланса
    if (t.type == "income") {
        totalBalanceUSD += amountInUSD;
    } else {
        totalBalanceUSD -= amountInUSD;
    }
}