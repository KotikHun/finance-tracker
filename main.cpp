#include <iostream>
#include <limits>
#include <iomanip>

#include "ConsoleUI.h"
#include "BudgetManager.h"
#include "Database.h"

int main() {

    initDatabase("finance.db");
    if (!initDatabase("finance.db")) {
        return 1;
    }

    BudgetManager manager("finance.db");

    bool isRunning = true;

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

            manager.addTransaction("income", category, currency, amount);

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

            manager.addTransaction("expense", category, currency, amount);

        } else if (choice == 3) {

            std::cout << std::fixed << std::setprecision(2);
            std::cout << "Total balances (1 USD = " << manager.getExchangeRate() << " RUB):" << std::endl;
            std::cout << "USD: " << manager.getBalanceUSD() << std::endl;
            std::cout << "RUB: " << manager.getBalanceRUB() << std::endl;
        } else if (choice == 0) {
            std::cout << "Goodbye!" << std::endl;
            isRunning = false;
        } else if (choice == 4) {
            printHistory(manager.getTransaction());
        } else if (choice == 5) {
            double newRate = readPositiveAmount("Enter new USD to RUB rate: ");
            manager.setExchangeRate( newRate );
            std::cout << "Exchange rate updated!" << std::endl;
        } else if (choice == 6) {
            printExpenseSummary(manager.getExpenseSummary());
        } else {
            std::cout << "Unknown option. Try again." << std::endl;
        }
    }
    return 0;
}