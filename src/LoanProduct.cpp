#include "LoanProduct.h"

LoanProduct::LoanProduct(const std::string& name) : name_(name) {}
const std::string& LoanProduct::getName() const { return name_; }

// ---- Споживчий кредит ----
ConsumerLoan::ConsumerLoan() : LoanProduct("Споживчий кредит") {}
double ConsumerLoan::annualRatePercent() const { return 24.0; }
double ConsumerLoan::maxAmount() const { return 200000.0; }
int ConsumerLoan::maxTermMonths() const { return 36; }
int ConsumerLoan::minScore() const { return 50; }

// ---- Автокредит ----
AutoLoan::AutoLoan() : LoanProduct("Автокредит") {}
double AutoLoan::annualRatePercent() const { return 18.0; }
double AutoLoan::maxAmount() const { return 1000000.0; }
int AutoLoan::maxTermMonths() const { return 60; }
int AutoLoan::minScore() const { return 60; }

// ---- Іпотека ----
MortgageLoan::MortgageLoan() : LoanProduct("Іпотека") {}
double MortgageLoan::annualRatePercent() const { return 14.0; }
double MortgageLoan::maxAmount() const { return 5000000.0; }
int MortgageLoan::maxTermMonths() const { return 240; }
int MortgageLoan::minScore() const { return 70; }
