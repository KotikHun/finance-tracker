#pragma once

#include <vector>
#include <string>
#include "Transaction.h"

void saveTransactions(const std::vector<Transaction>& transactions, const std::string& filename);
void loadTransactions(std::vector<Transaction>& transactions, double& totalBalanceUSD, double usdToRubRate, const std::string& filename);