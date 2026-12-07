#include <iostream>
#include <string>
#include <limits>
#include <vector>

struct Transaction {
    std::string type; // "income" or "expense"
    std::string category; // "Food" , "Salary" and ather
    double amount = 0.0; // sum transaction
};

void printMenu() {
    std::cout << "=== Finance Tracker ===" << std::endl;
    std::cout << "1. Add income" << std::endl;
    std::cout << "2. Add expense" << std::endl;
    std::cout << "3. Show balance" << std::endl;
    std::cout << "4. Show history" << std::endl;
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

void printHistory( const std::vector<Transaction>& transactions, const std::string& currency) {
    if (transactions.empty()) {
        std::cout << "No transactions yet." << std::endl;
        return;
    } else {
        for (const Transaction& item : transactions) {
            std::cout << "[" << item.type << "] " << item.category
          << ": " << item.amount << " " << currency << std::endl;
        }
    }
}

int main() {

    std::vector <Transaction> transactions;
    std::string currency;

    std::cout << "What currency do you use (USD or RUB)? ";
    std::cin >> currency;

    bool isRunning = true;
    double balance = 0.0;

    while (isRunning) {
        printMenu();

        int choice = readChoice();

        if (choice == 1) {
            double amount = readPositiveAmount("Your income: ");

            std::string category;
            std::cout << "Category (e.g. Salary, Gift): ";
            std::cin >> category;

            balance += amount;

            Transaction t;
            t.type = "income";
            t.category = category;
            t.amount = amount;

            transactions.push_back(t);

        } else if (choice == 2) {
            double amount = readPositiveAmount("Your expense: ");

            std::string category;
            std::cout << "Category (e.g. Food, Taxi): ";
            std::cin >> category;

            balance -=amount;

            Transaction t;
            t.type = "expense";
            t.category = category;
            t.amount = amount;

            transactions.push_back(t);


        } else if (choice == 3) {
            std::cout << "Your balance (" << currency << "): " << balance << std::endl;
        } else if (choice == 0) {
            std::cout << "Goodbye!" << std::endl;
            isRunning = false;
        } else if (choice == 4) {
            printHistory(transactions, currency);
        } else {
            std::cout << "Unknown option. Try again." << std::endl << std::endl;
        }
    }
    return 0;
}