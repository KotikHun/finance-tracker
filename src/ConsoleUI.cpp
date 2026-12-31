#include <iomanip>
#include <iostream>
#include <limits>

#include "ConsoleUI.h"

void printMenu() {
    std::cout << std::endl;
    std::cout << "=== Finance Tracker ===" << std::endl;
    std::cout << "1. Add income" << std::endl;
    std::cout << "2. Add expense" << std::endl;
    std::cout << "3. Show balance" << std::endl;
    std::cout << "4. Show history" << std::endl;
    std::cout << "5. Change exchange rate" << std::endl;
    std::cout << "6. Show expense summary" << std::endl;
    std::cout << "0. Exit" << std::endl;
}

int readChoice() {
    int value = 0;
    while (true) {
        std::cout << "Choose an option: ";
        if (std::cin >> value) {
            if (std::cin.peek() != '\n') {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input! Please enter a number." << std::endl;
            } else {
                return value;
            }
        } else {
            // Если ввели не число, чистим.
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please enter a number." << std::endl;
        }
    }
}

double readPositiveAmount(const std::string& prompt) {
    double amount = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> amount) {
            if (std::cin.peek() != '\n') {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input! Please enter a valid number." << std::endl;
            } else if (amount > 0) {
                return amount;
            } else {
                std::cout << "Amount must be positive!" << std::endl;
            }
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please enter a number." << std::endl;
        }
    }
}

void printHistory( const std::vector<Transaction>& transactions) {
    if (transactions.empty()) {
        std::cout << "No transactions yet." << std::endl;
        return;
    } else {
        for (const Transaction& item : transactions) {
            std::cout << "[" << item.type << "] " << item.category
          << ": " << item.amount << " " << item.currency << std::endl;
        }
    }
}



std::string readCurrency() {
    std::string currency;
    while (true) {
        std::cout << "Choose currency (USD or RUB): ";
        std::cin >> currency;
        if ( currency == "USD" || currency == "RUB") {
            return currency;
        }
        std::cout << "Invalid currency! Please enter USD or RUB." << std::endl;
    }
}

void printExpenseSummary(const std::vector<CategorySummary>& summary) {
    if (summary.empty()) {
        std::cout << "No expenses yet." << std::endl;
        return;
    } else {
        std::cout << "=== Expense Summary ===" << std::endl;
        std::cout << std::fixed << std::setprecision(2);

        for (const CategorySummary& item : summary) {
            std::cout << "[" << item.category << "] " << item.total
          << " " << item.currency << std::endl;
        }
    }
}

