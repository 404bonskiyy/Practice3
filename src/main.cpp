#include <iomanip>
#include <iostream>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <exception>

#include "Finance.h"
#include "LoanSystem.h"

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

double readDouble(const std::string& prompt) {
    while (true) {
        std::string text = readLine(prompt);
        std::replace(text.begin(), text.end(), ',', '.');
        try {
            std::size_t pos = 0;
            double value = std::stod(text, &pos);
            if (pos == text.size()) {
                return value;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Помилка: введіть число (наприклад, 15000.50).\n";
    }
}

// ---------- відображення ----------

void printProduct(int number, const LoanProduct& product) {
    std::cout << number << ". " << product.getName() << " — " << product.annualRatePercent()
              << "% річних, до " << formatMoney(product.maxAmount()) << " грн, до "
              << product.maxTermMonths() << " міс. (мінімальний бал " << product.minScore() << ")\n";
}

void printApplications(const std::vector<const Application*>& applications) {
    if (applications.empty()) {
        std::cout << "Заявок немає.\n";
        return;
    }
    for (const Application* app : applications) {
        std::cout << "№" << app->id() << " | " << app->client().getFullName()
                  << " | " << app->product().getName()
                  << " | " << formatMoney(app->amount()) << " грн, " << app->termMonths() << " міс."
                  << " | " << toString(app->stage())
                  << (app->score() >= 0 ? " | бал " + std::to_string(app->score()) : "")
                  << '\n';
        if (!app->note().empty()) {
            std::cout << "     ↳ " << app->note() << '\n';
        }
    }
}

// ---------- сценарії меню ----------

void productsFlow(const LoanSystem& system) {
    std::cout << "\nКредитні продукти:\n";
    int number = 1;
    for (const auto& product : system.products()) {
        printProduct(number++, *product);
    }
}

void submitFlow(LoanSystem& system) {
    productsFlow(system);
    std::string name = readLine("ПІБ клієнта: ");
    std::string passport = readLine("Номер паспорта: ");
    int age = readInt("Вік: ");
    double income = readDouble("Щомісячний дохід, грн: ");
    double obligations = readDouble("Поточні щомісячні платежі за іншими кредитами, грн: ");
    int history = readInt("Кредитна історія (1 — добра, 2 — відсутня, 3 — негативна): ");
    if (history < 1 || history > 3) {
        std::cout << "Помилка: оберіть 1, 2 або 3.\n";
        return;
    }
    int product = readInt("Номер продукту: ");
    double amount = readDouble("Сума кредиту, грн: ");
    int term = readInt("Строк, міс.: ");

    static const CreditHistory histories[] = {CreditHistory::Good, CreditHistory::None, CreditHistory::Bad};
    Client client(name, passport, age, income, obligations, histories[history - 1]);
    std::string message;
    system.submitApplication(client, product - 1, amount, term, message);
    std::cout << message << '\n';
}

void verifyFlow(LoanSystem& system) {
    int id = readInt("ID заявки: ");
    std::string message;
    system.verifyClient(id, message);
    std::cout << message << '\n';
}

void blacklistFlow(LoanSystem& system) {
    std::string passport = readLine("Номер паспорта для чорного списку: ");
    std::string message;
    system.addToBlacklist(passport, message);
    std::cout << message << '\n';
}

void scoreFlow(LoanSystem& system) {
    int id = readInt("ID заявки: ");
    std::string message;
    system.scoreApplication(id, message);
    std::cout << message << '\n';
}

void listFlow(const LoanSystem& system) {
    std::vector<const Application*> all;
    for (const Application& app : system.applications()) {
        all.push_back(&app);
    }
    printApplications(all);
}

void printMenu() {
    std::cout << "\n=== Оформлення та видача кредиту ===\n"
              << "1. Кредитні продукти\n"
              << "2. Подати заявку\n"
              << "3. Список заявок\n"
              << "4. Перевірити дані клієнта\n"
              << "5. Додати паспорт до чорного списку\n"
              << "6. Скоринг і рішення\n"
              << "0. Вихід\n";
}

}  // namespace

int main() {
    LoanSystem system;

    bool running = true;
    while (running) {
        printMenu();
        int choice = readInt("Ваш вибір: ");
        switch (choice) {
            case 1: productsFlow(system); break;
            case 2: submitFlow(system); break;
            case 3: listFlow(system); break;
            case 4: verifyFlow(system); break;
            case 5: blacklistFlow(system); break;
            case 6: scoreFlow(system); break;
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
