#pragma once

#include <string>
#include "Transaction.h"

bool initDatabase(const std::string& dbPath);
bool insertTransaction(const std::string& dbPath, const Transaction& t);