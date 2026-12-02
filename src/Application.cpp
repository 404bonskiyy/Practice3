#include "Application.h"

#include <utility>

std::string toString(Stage stage) {
    switch (stage) {
        case Stage::Submitted: return "Подано";
        case Stage::Verified:  return "Дані перевірено";
        case Stage::Approved:  return "Схвалено";
        case Stage::Rejected:  return "Відхилено";
        case Stage::Signed:    return "Договір підписано";
        case Stage::Disbursed: return "Кошти видано";
        case Stage::Cancelled: return "Скасовано";
    }
    return "Невідомо";
}

bool isFinal(Stage stage) {
    return stage == Stage::Rejected || stage == Stage::Disbursed || stage == Stage::Cancelled;
}

Application::Application(int id,
                         const Client& client,
                         std::shared_ptr<LoanProduct> product,
                         double amount,
                         int termMonths)
    : id_(id),
      client_(client),
      product_(std::move(product)),
      amount_(amount),
      termMonths_(termMonths),
      stage_(Stage::Submitted) {}

int Application::id() const { return id_; }
const Client& Application::client() const { return client_; }
const LoanProduct& Application::product() const { return *product_; }
double Application::amount() const { return amount_; }
int Application::termMonths() const { return termMonths_; }
Stage Application::stage() const { return stage_; }

void Application::setStage(Stage stage) { stage_ = stage; }

const std::string& Application::note() const { return note_; }
void Application::setNote(const std::string& note) { note_ = note; }

int Application::score() const { return score_; }
double Application::monthlyPayment() const { return monthlyPayment_; }
void Application::setScore(int score) { score_ = score; }
void Application::setMonthlyPayment(double payment) { monthlyPayment_ = payment; }
