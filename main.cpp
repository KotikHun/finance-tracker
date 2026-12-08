#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <fstream>
#include <sstream>

struct Transaction {
    std::string type; // "income" or "expense"
    std::string category; // "Food" , "Salary" and ather
    std::string currency;
    double amount = 0.0; // sum transaction
};

void printMenu();
int readChoice();
std::string readCurrency();

double readPositiveAmount(const std::string& prompt);
void printHistory( const std::vector<Transaction>& transactions);

void saveTransactions(const std::vector<Transaction>& transactions, const std::string& filename);
void loadTransactions(std::vector<Transaction>& transactions, double& balanceUSD, double& balanceRUB, const std::string& filename);
void applyTransactionToBalances( const Transaction& t,double& balanceUSD,double& balanceRUB);

int main() {

    const std::string filename = "transactions.csv";
    std::vector <Transaction> transactions;

    bool isRunning = true;
    double balanceUSD = 0.0;
    double balanceRUB = 0.0;

    loadTransactions(transactions, balanceUSD, balanceRUB, filename);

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
            applyTransactionToBalances(t, balanceUSD, balanceRUB);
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
            applyTransactionToBalances(t, balanceUSD, balanceRUB);
            saveTransactions(transactions, filename);

        } else if (choice == 3) {
            std::cout << "Your balances:" << std::endl;
            std::cout << "USD: " << balanceUSD << std::endl;
            std::cout << "RUB: " << balanceRUB << std::endl;
        } else if (choice == 0) {
            std::cout << "Goodbye!" << std::endl;
            isRunning = false;
        } else if (choice == 4) {
            printHistory(transactions);
        } else {
            std::cout << "Unknown option. Try again." << std::endl;
        }
    }
    return 0;
}

void printMenu() {
    std::cout << std::endl;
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

void saveTransactions(const std::vector<Transaction>& transactions, const std::string& filename) {
    std::ofstream file(filename); // open file to write
    if (!file.is_open()) {
        std::cout << "Error: could not save file!" << std::endl;
        return;
    }

    for (const Transaction& item : transactions) {
        file << item.type << ";" << item.category << ";" << item.currency << ";" << item.amount << "\n";
    }
}

void loadTransactions(std::vector<Transaction>& transactions, double& balanceUSD,
               double& balanceRUB,
               const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return; // файла ещё нет (первый запуск) — это не ошибка, просто выходим
    }
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) {
            continue; // пропустить пустую строку, если встретилась
        }
        std::stringstream ss(line); // превращаем строку в поток для разбора
        Transaction t;
        std::string amountStr;

        std::getline(ss, t.type, ';');
        std::getline(ss, t.category, ';');
        std::getline(ss, t.currency, ';');
        std::getline(ss, amountStr);

        t.amount = std::stod(amountStr);
        transactions.push_back(t);
        applyTransactionToBalances( t, balanceUSD, balanceRUB);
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

void applyTransactionToBalances( const Transaction& t,double& balanceUSD,double& balanceRUB) {

    double delta = 0.0;
    if (t.type == "income") {
        delta = t.amount;
    } else {
        delta = -t.amount;
    }

    if (t.currency == "USD") {
        balanceUSD += delta;
    } else if (t.currency == "RUB") {
        balanceRUB += delta;
    }
}