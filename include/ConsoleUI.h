#pragma once

#include <vector>
#include <string>

#include "Transaction.h"


void printMenu();
int readChoice();
std::string readCurrency();

double readPositiveAmount(const std::string& prompt);
void printHistory( const std::vector<Transaction>& transactions);
void printExpenseSummary(const std::vector<CategorySummary>& summary);
