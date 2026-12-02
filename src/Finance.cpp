#include "Finance.h"

#include <cmath>
#include <iomanip>
#include <sstream>

std::string formatMoney(double amount) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << std::fabs(amount);
    const std::string text = out.str();

    const std::size_t dot = text.find('.');
    const std::string integer = text.substr(0, dot);
    const std::string fraction = text.substr(dot);

    // Групуємо розряди по три справа наліво
    std::string grouped;
    int count = 0;
    for (int i = static_cast<int>(integer.size()) - 1; i >= 0; --i) {
        grouped.insert(grouped.begin(), integer[i]);
        if (++count % 3 == 0 && i > 0) {
            grouped.insert(grouped.begin(), ' ');
        }
    }
    const std::string sign = amount < 0 ? "-" : "";
    return sign + grouped + fraction;
}

double annuityPayment(double amount, double annualRatePercent, int months) {
    if (months <= 0) {
        return amount;
    }
    const double monthlyRate = annualRatePercent / 12.0 / 100.0;
    if (monthlyRate == 0.0) {
        return amount / months;
    }
    return amount * monthlyRate / (1.0 - std::pow(1.0 + monthlyRate, -months));
}
