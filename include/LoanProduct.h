#pragma once
#include <string>

// Кредитний продукт. Конкретні продукти задають власні умови (поліморфізм).
class LoanProduct {
public:
    explicit LoanProduct(const std::string& name);
    virtual ~LoanProduct() = default;

    const std::string& getName() const;

    virtual double annualRatePercent() const = 0;  // річна ставка, %
    virtual double maxAmount() const = 0;          // максимальна сума, грн
    virtual int maxTermMonths() const = 0;         // максимальний строк, міс.
    virtual int minScore() const = 0;              // мінімальний скоринговий бал для схвалення

private:
    std::string name_;
};

class ConsumerLoan : public LoanProduct {
public:
    ConsumerLoan();
    double annualRatePercent() const override;
    double maxAmount() const override;
    int maxTermMonths() const override;
    int minScore() const override;
};

class AutoLoan : public LoanProduct {
public:
    AutoLoan();
    double annualRatePercent() const override;
    double maxAmount() const override;
    int maxTermMonths() const override;
    int minScore() const override;
};

class MortgageLoan : public LoanProduct {
public:
    MortgageLoan();
    double annualRatePercent() const override;
    double maxAmount() const override;
    int maxTermMonths() const override;
    int minScore() const override;
};
