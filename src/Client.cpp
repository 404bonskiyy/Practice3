#include "Client.h"

std::string toString(CreditHistory history) {
    switch (history) {
        case CreditHistory::Good: return "Добра";
        case CreditHistory::None: return "Відсутня";
        case CreditHistory::Bad:  return "Негативна";
    }
    return "Невідомо";
}

Client::Client(const std::string& fullName,
               const std::string& passportNo,
               int age,
               double monthlyIncome,
               double monthlyObligations,
               CreditHistory history)
    : fullName_(fullName),
      passportNo_(passportNo),
      age_(age),
      monthlyIncome_(monthlyIncome),
      monthlyObligations_(monthlyObligations),
      history_(history) {}

const std::string& Client::getFullName() const { return fullName_; }
const std::string& Client::getPassportNo() const { return passportNo_; }
int Client::getAge() const { return age_; }
double Client::getMonthlyIncome() const { return monthlyIncome_; }
double Client::getMonthlyObligations() const { return monthlyObligations_; }
CreditHistory Client::getCreditHistory() const { return history_; }
