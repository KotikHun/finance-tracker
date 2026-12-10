#include "Storage.h"

#include <iostream>
#include <fstream>
#include <sstream>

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

void loadTransactions(std::vector<Transaction>& transactions, double& totalBalanceUSD, double usdToRubRate, const std::string& filename) {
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
        applyTransactionToBalance( t,totalBalanceUSD,usdToRubRate);
    }
}