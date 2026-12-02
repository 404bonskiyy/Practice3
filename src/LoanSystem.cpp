#include "LoanSystem.h"

#include <algorithm>
#include <cctype>

#include "Finance.h"

namespace {

bool allDigits(const std::string& text) {
    return !text.empty() && std::all_of(text.begin(), text.end(),
        [](char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; });
}

// Допустимі формати: ID-картка (9 цифр) або паспорт старого зразка (2 великі літери + 6 цифр)
bool isValidPassport(const std::string& passport) {
    if (passport.size() == 9) {
        return allDigits(passport);
    }
    if (passport.size() == 8) {
        return passport[0] >= 'A' && passport[0] <= 'Z' &&
               passport[1] >= 'A' && passport[1] <= 'Z' &&
               allDigits(passport.substr(2));
    }
    return false;
}

std::string notFound(int id) {
    return "Заявку з ID " + std::to_string(id) + " не знайдено.";
}

}  // namespace

LoanSystem::LoanSystem() {
    products_.push_back(std::make_shared<ConsumerLoan>());
    products_.push_back(std::make_shared<AutoLoan>());
    products_.push_back(std::make_shared<MortgageLoan>());
}

const std::vector<std::shared_ptr<LoanProduct>>& LoanSystem::products() const { return products_; }
const std::vector<Application>& LoanSystem::applications() const { return applications_; }

const Application* LoanSystem::find(int id) const {
    auto it = std::find_if(applications_.begin(), applications_.end(),
        [id](const Application& a) { return a.id() == id; });
    return it == applications_.end() ? nullptr : &(*it);
}

Application* LoanSystem::findApplication(int id) {
    auto it = std::find_if(applications_.begin(), applications_.end(),
        [id](const Application& a) { return a.id() == id; });
    return it == applications_.end() ? nullptr : &(*it);
}

void LoanSystem::log(const std::string& event) {
    eventLog_.push(std::to_string(eventLog_.size() + 1) + ". " + event);
}

// ---------- етап 1: подача заявки ----------

int LoanSystem::submitApplication(const Client& client, int productIndex, double amount,
                                  int termMonths, std::string& message) {
    if (client.getFullName().empty() || client.getPassportNo().empty()) {
        message = "ПІБ і номер паспорта не можуть бути порожніми.";
        return -1;
    }
    if (productIndex < 0 || productIndex >= static_cast<int>(products_.size())) {
        message = "Невідомий кредитний продукт.";
        return -1;
    }
    const std::shared_ptr<LoanProduct>& product = products_[productIndex];

    // Обмеження продукту за сумою та строком
    if (amount <= 0 || amount > product->maxAmount()) {
        message = "Сума має бути більшою за 0 і не перевищувати " +
                  formatMoney(product->maxAmount()) + " грн для продукту «" + product->getName() + "».";
        return -1;
    }
    if (termMonths < 1 || termMonths > product->maxTermMonths()) {
        message = "Строк має бути від 1 до " + std::to_string(product->maxTermMonths()) +
                  " міс. для продукту «" + product->getName() + "».";
        return -1;
    }

    // У клієнта не може бути двох активних заявок одночасно
    for (const Application& other : applications_) {
        if (other.client().getPassportNo() == client.getPassportNo() && !isFinal(other.stage())) {
            message = "У клієнта вже є активна заявка (ID " + std::to_string(other.id()) + ").";
            return -1;
        }
    }

    int id = nextId_++;
    applications_.emplace_back(id, client, product, amount, termMonths);
    reviewQueue_.push(id);

    message = "Заявку №" + std::to_string(id) + " подано: " + client.getFullName() + ", " +
              product->getName() + ", " + formatMoney(amount) + " грн на " +
              std::to_string(termMonths) + " міс.";
    log("Подано заявку №" + std::to_string(id) + " (" + client.getFullName() + ")");
    return id;
}

// ---------- етап 2: перевірка даних клієнта ----------

// Повертає опис першої виявленої проблеми або порожній рядок, якщо все гаразд
std::string LoanSystem::verificationProblem(const Application& app) const {
    const Client& client = app.client();
    if (!isValidPassport(client.getPassportNo())) {
        return "некоректний номер паспорта (очікується 9 цифр або 2 літери + 6 цифр)";
    }
    if (isBlacklisted(client.getPassportNo())) {
        return "клієнт у чорному списку";
    }
    if (client.getAge() < 21 || client.getAge() > 65) {
        return "вік клієнта має бути від 21 до 65 років";
    }
    // Вік на момент завершення договору
    if (client.getAge() + (app.termMonths() + 11) / 12 > 70) {
        return "на момент завершення договору клієнту буде більше 70 років";
    }
    if (client.getMonthlyIncome() <= 0) {
        return "відсутнє підтверджене джерело доходу";
    }
    return "";
}

void LoanSystem::reject(Application& app, const std::string& reason) {
    app.setStage(Stage::Rejected);
    app.setNote(reason);
    log("Заявку №" + std::to_string(app.id()) + " відхилено: " + reason);
}

bool LoanSystem::verifyClient(int id, std::string& message) {
    Application* app = findApplication(id);
    if (app == nullptr) {
        message = notFound(id);
        return false;
    }
    if (app->stage() != Stage::Submitted) {
        message = "Перевірка неможлива: заявка на етапі «" + toString(app->stage()) + "».";
        return false;
    }

    std::string problem = verificationProblem(*app);
    if (!problem.empty()) {
        reject(*app, "Перевірку не пройдено: " + problem + ".");
        message = "Заявку відхилено. " + app->note();
        return false;
    }

    app->setStage(Stage::Verified);
    app->setNote("Дані клієнта перевірено.");
    message = "Дані клієнта перевірено. Заявка №" + std::to_string(id) + " готова до скорингу.";
    log("Перевірено заявку №" + std::to_string(id));
    return true;
}

bool LoanSystem::addToBlacklist(const std::string& passportNo, std::string& message) {
    if (passportNo.empty()) {
        message = "Номер паспорта не може бути порожнім.";
        return false;
    }
    if (!blacklist_.insert(passportNo).second) {
        message = "Паспорт " + passportNo + " уже є в чорному списку.";
        return false;
    }
    message = "Паспорт " + passportNo + " додано до чорного списку.";
    log("Чорний список: " + passportNo);
    return true;
}

bool LoanSystem::isBlacklisted(const std::string& passportNo) const {
    return blacklist_.count(passportNo) > 0;
}

// ---------- етап 3: скоринг і рішення ----------

bool LoanSystem::scoreApplication(int id, std::string& message) {
    Application* app = findApplication(id);
    if (app == nullptr) {
        message = notFound(id);
        return false;
    }
    if (app->stage() != Stage::Verified) {
        message = "Скоринг неможливий: заявка на етапі «" + toString(app->stage()) +
                  "», потрібна перевірка даних.";
        return false;
    }

    const Client& client = app->client();
    const LoanProduct& product = app->product();
    const double payment = annuityPayment(app->amount(), product.annualRatePercent(), app->termMonths());
    // Частка доходу, яку займуть усі щомісячні платежі разом із новим
    const double load = (payment + client.getMonthlyObligations()) / client.getMonthlyIncome();
    app->setMonthlyPayment(payment);

    // Жорсткі правила: відмова без підрахунку балів
    if (client.getCreditHistory() == CreditHistory::Bad) {
        reject(*app, "Відмова: негативна кредитна історія.");
        message = app->note();
        return false;
    }
    if (load > 0.5) {
        reject(*app, "Відмова: щомісячні платежі становитимуть " +
                     std::to_string(static_cast<int>(load * 100)) + "% доходу (максимум 50%).");
        message = app->note();
        return false;
    }

    // Бали: навантаження на дохід (до 50) + кредитна історія (до 35) + вік (до 15)
    int score = 0;
    score += load <= 0.3 ? 50 : (load <= 0.4 ? 35 : 15);
    score += client.getCreditHistory() == CreditHistory::Good ? 35 : 15;
    score += (client.getAge() >= 25 && client.getAge() <= 55) ? 15 : 5;
    app->setScore(score);

    if (score < product.minScore()) {
        reject(*app, "Відмова: скоринговий бал " + std::to_string(score) +
                     " нижчий за мінімальний " + std::to_string(product.minScore()) + ".");
        message = app->note();
        return false;
    }

    app->setStage(Stage::Approved);
    app->setNote("Схвалено зі скоринговим балом " + std::to_string(score) + ".");
    message = "Заявку схвалено: бал " + std::to_string(score) + " (мінімум " +
              std::to_string(product.minScore()) + "). Щомісячний платіж: " +
              formatMoney(payment) + " грн.";
    log("Схвалено заявку №" + std::to_string(id) + " (бал " + std::to_string(score) + ")");
    return true;
}
