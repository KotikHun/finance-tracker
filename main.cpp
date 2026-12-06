#include <iostream>
#include <string>
int main() {

    std::string currency;

    std::cout << "What currency do you use (USD or RUB)? ";
    std::cin >> currency;

    bool isRunning = true;
    double balance = 0.0;

    while (isRunning) {
        std::cout << "=== Finance Tracker ===" << std::endl;
        std::cout << "1. Add income" << std::endl;
        std::cout << "2. Add expense" << std::endl;
        std::cout << "3. Show balance" << std::endl;
        std::cout << "0. Exit" << std::endl;
        std::cout << "Choose an option: ";

        int choice = 0;
        std::cin >> choice;

        double amount = 0.0;

        if (choice == 1) {
            std::cout << "Your income: ";
            std::cin >> amount;

            if (amount > 0) {
                balance += amount;
            } else {
                std::cout << "Amount must be positive!" << std::endl;
            }
        } else if (choice == 2) {
            std::cout << "Your expense: ";
            std::cin >> amount;

            if (amount > 0) {
                balance -= amount;
            } else {
                std::cout << "Amount must be positive!" << std::endl;
            }
        } else if (choice == 3) {
            std::cout << "Your balance (" << currency << "): " << balance << std::endl;
        } else if (choice == 0){
            std::cout << "Goodbye!" << std::endl;
            isRunning = false;
        } else {
            std::cout << "Unknown option. Try again." << std::endl << std::endl;
        }
    }
    return 0;
}