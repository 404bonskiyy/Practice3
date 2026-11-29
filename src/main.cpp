#include <iomanip>
#include <iostream>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <exception>

#include "Finance.h"
#include "LoanProduct.h"

namespace {

// ---------- допоміжні функції введення ----------

[[noreturn]] void exitOnEof() {
    std::cout << "\nКінець вводу. Роботу завершено.\n";
    std::exit(0);
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin >> std::ws, line)) {
        exitOnEof();
    }
    return line;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::string text = readLine(prompt);
        try {
            std::size_t pos = 0;
            int value = std::stoi(text, &pos);
            if (pos == text.size()) {
                return value;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Помилка: введіть ціле число.\n";
    }
}

// ---------- відображення ----------

void printProduct(int number, const LoanProduct& product) {
    std::cout << number << ". " << product.getName() << " — " << product.annualRatePercent()
              << "% річних, до " << formatMoney(product.maxAmount()) << " грн, до "
              << product.maxTermMonths() << " міс. (мінімальний бал " << product.minScore() << ")\n";
}

// ---------- сценарії меню ----------

void productsFlow() {
    ConsumerLoan consumer;
    AutoLoan car;
    MortgageLoan mortgage;
    std::cout << "\nКредитні продукти:\n";
    printProduct(1, consumer);
    printProduct(2, car);
    printProduct(3, mortgage);
}

void printMenu() {
    std::cout << "\n=== Оформлення та видача кредиту ===\n"
              << "1. Кредитні продукти\n"
              << "0. Вихід\n";
}

}  // namespace

int main() {

    bool running = true;
    while (running) {
        printMenu();
        int choice = readInt("Ваш вибір: ");
        switch (choice) {
            case 1: productsFlow(); break;
            case 0:
                running = false;
                break;
            default:
                std::cout << "Невідомий пункт меню.\n";
        }
    }
    std::cout << "Роботу завершено.\n";
    return 0;
}
