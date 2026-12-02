#pragma once
#include <string>

// Форматує суму: 1234567.5 -> "1 234 567.50"
std::string formatMoney(double amount);

// Щомісячний ануїтетний платіж: P * r / (1 - (1 + r)^-n), де r — місячна ставка
double annuityPayment(double amount, double annualRatePercent, int months);
