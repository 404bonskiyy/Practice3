#pragma once
#include <memory>
#include <string>

#include "Client.h"
#include "LoanProduct.h"

// Етапи обробки заявки
enum class Stage {
    Submitted,  // подано
    Verified,   // дані клієнта перевірено
    Approved,   // схвалено
    Rejected,   // відхилено (кінцевий етап)
    Signed,     // договір підписано
    Disbursed,  // кошти видано (кінцевий етап)
    Cancelled   // скасовано (кінцевий етап)
};

std::string toString(Stage stage);

// Кінцевий етап: подальша обробка заявки неможлива
bool isFinal(Stage stage);

// Заявка на кредит
class Application {
public:
    Application(int id,
                const Client& client,
                std::shared_ptr<LoanProduct> product,
                double amount,
                int termMonths);

    int id() const;
    const Client& client() const;
    const LoanProduct& product() const;
    double amount() const;
    int termMonths() const;
    Stage stage() const;

    void setStage(Stage stage);

    // Пояснення до поточного стану (наприклад, причина відмови)
    const std::string& note() const;
    void setNote(const std::string& note);

    int score() const;  // -1, якщо скоринг ще не проводився
    double monthlyPayment() const;
    void setScore(int score);
    void setMonthlyPayment(double payment);

private:
    int id_;
    Client client_;
    std::shared_ptr<LoanProduct> product_;
    double amount_;
    int termMonths_;
    Stage stage_;
    std::string note_;
    int score_ = -1;
    double monthlyPayment_ = 0.0;
};
