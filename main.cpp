#include <iostream>
#include <string>
int main() {

    std::string currency;
    double income = 0.0;
    double expense = 0.0;

    std::cout << "What currency do you use (USD or RUB)? ";
    std::cin >> currency;

    std::cout << "What is your income? ";
    std::cin >> income;

    std::cout << "What is your expense? ";
    std::cin >> expense;

    double balance = income - expense;

    std::cout << "Your balance (" << currency << "): "<< balance;

    return 0;
}