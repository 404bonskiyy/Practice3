#pragma once
#include <cstddef>
#include <memory>
#include <queue>
#include <stack>
#include <string>
#include <vector>
#include <set>

#include "Application.h"
#include "Client.h"
#include "LoanProduct.h"

// Головний клас: керує процесом оформлення та видачі кредиту.
// Кожен етап повертає true, якщо заявка просунулась далі; інакше false,
// а причина (відмова, порушення послідовності) записується в message.
class LoanSystem {
public:
    LoanSystem();

    const std::vector<std::shared_ptr<LoanProduct>>& products() const;
    const std::vector<Application>& applications() const;
    const Application* find(int id) const;

    // Етап 1. Подача заявки. Повертає ID або -1, якщо заявку не прийнято
    int submitApplication(const Client& client, int productIndex, double amount,
                          int termMonths, std::string& message);

    // Етап 2. Перевірка даних клієнта (лише для щойно поданої заявки)
    bool verifyClient(int id, std::string& message);

    // Чорний список паспортів
    bool addToBlacklist(const std::string& passportNo, std::string& message);
    bool isBlacklisted(const std::string& passportNo) const;

    // Етап 3. Скоринг і рішення (лише після перевірки даних)
    bool scoreApplication(int id, std::string& message);

private:
    Application* findApplication(int id);
    void log(const std::string& event);
    void reject(Application& app, const std::string& reason);
    std::string verificationProblem(const Application& app) const;

    std::vector<std::shared_ptr<LoanProduct>> products_;
    std::vector<Application> applications_;
    int nextId_ = 1;
    std::stack<std::string> eventLog_;  // журнал подій (стек: зверху — найновіша)
    std::queue<int> reviewQueue_;       // черга заявок на розгляд (FIFO)
    std::set<std::string> blacklist_;   // чорний список паспортів
};
