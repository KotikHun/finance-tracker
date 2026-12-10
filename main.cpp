#include <iostream>
#include <limits>
#include <iomanip>

#include "Transaction.h"
#include "Storage.h"
#include "ConsoleUI.h"

int main() {

    const std::string filename = "transactions.csv";
    std::vector <Transaction> transactions;

    bool isRunning = true;
    double totalBalanceUSD = 0.0;
    double usdToRubRate = 90.0;

    loadTransactions(transactions, totalBalanceUSD, usdToRubRate, filename);

    while (isRunning) {
        printMenu();

        int choice = readChoice();

        if (choice == 1) {
            double amount = readPositiveAmount("Your income: ");
            std::string currency = readCurrency();

            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::string category;
            std::cout << "Category (e.g. Salary, Gift): ";
            std::getline(std::cin , category);
            if (category.empty()) {
                category = "Other";
            }

            Transaction t;
            t.type = "income";
            t.category = category;
            t.currency = currency;
            t.amount = amount;

            transactions.push_back(t);
            applyTransactionToBalance(t, totalBalanceUSD, usdToRubRate);
            saveTransactions(transactions, filename);

        } else if (choice == 2) {
            double amount = readPositiveAmount("Your expense: ");
            std::string currency = readCurrency();

            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::string category;
            std::cout << "Category (e.g. Food, Taxi): ";
            std::getline(std::cin , category);
            if (category.empty()) {
                category = "Other";
            }

            Transaction t;
            t.type = "expense";
            t.category = category;
            t.currency = currency;
            t.amount = amount;

            transactions.push_back(t);
            applyTransactionToBalance(t, totalBalanceUSD, usdToRubRate);
            saveTransactions(transactions, filename);

        } else if (choice == 3) {
            double totalBalanceRUB = totalBalanceUSD * usdToRubRate;

            std::cout << std::fixed << std::setprecision(2);
            std::cout << "Total balances (1 USD = " << usdToRubRate << " RUB):" << std::endl;
            std::cout << "USD: " << totalBalanceUSD << std::endl;
            std::cout << "RUB: " << totalBalanceRUB << std::endl;
        } else if (choice == 0) {
            std::cout << "Goodbye!" << std::endl;
            isRunning = false;
        } else if (choice == 4) {
            printHistory(transactions);
        } else if (choice == 5) {
            usdToRubRate = readPositiveAmount("Enter new USD to RUB rate: ");
            totalBalanceUSD = 0.0;
            for (const Transaction& item : transactions) {
                applyTransactionToBalance(item, totalBalanceUSD, usdToRubRate);
            }
            std::cout << "Exchange rate updated!" << std::endl;
        }else {
            std::cout << "Unknown option. Try again." << std::endl;
        }
    }
    return 0;
}
