#pragma once
#include <string>

// Кредитна історія клієнта
enum class CreditHistory {
    Good,  // добра
    None,  // відсутня
    Bad    // негативна
};

std::string toString(CreditHistory history);

// Клієнт, який подає заявку на кредит
class Client {
public:
    Client(const std::string& fullName,
           const std::string& passportNo,
           int age,
           double monthlyIncome,
           double monthlyObligations,
           CreditHistory history);

    const std::string& getFullName() const;
    const std::string& getPassportNo() const;
    int getAge() const;
    double getMonthlyIncome() const;
    double getMonthlyObligations() const;  // поточні щомісячні платежі за іншими кредитами
    CreditHistory getCreditHistory() const;

private:
    std::string fullName_;
    std::string passportNo_;
    int age_;
    double monthlyIncome_;
    double monthlyObligations_;
    CreditHistory history_;
};
