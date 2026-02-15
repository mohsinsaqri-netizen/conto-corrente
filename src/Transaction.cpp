#include "Transaction.hpp"

#include <stdexcept>

namespace finance {

std::string transactionTypeToString(TransactionType type) {
    if (type == INCOME) {
        return "INCOME";
    }
    return "EXPENSE";
}

TransactionType transactionTypeFromString(const std::string& value) {
    if (value == "INCOME") {
        return INCOME;
    }
    if (value == "EXPENSE") {
        return EXPENSE;
    }
    throw std::invalid_argument("Tipo transazione non valido: " + value);
}

Transaction::Transaction(const std::string& id,
                         const std::string& date,
                         const std::string& description,
                         double amount)
    : id_(id), date_(date), description_(description), amount_(amount) {
    validate();
}

void Transaction::validate() const {
    if (id_.empty()) {
        throw std::invalid_argument("ID vuoto");
    }
    if (date_.empty()) {
        throw std::invalid_argument("Data vuota");
    }
    if (amount_ <= 0.0) {
        throw std::invalid_argument("Importo deve essere > 0");
    }
}

std::string Transaction::getId() const { return id_; }
std::string Transaction::getDate() const { return date_; }
std::string Transaction::getDescription() const { return description_; }
double Transaction::getAmount() const { return amount_; }

IncomeTransaction::IncomeTransaction(const std::string& id,
                                     const std::string& date,
                                     const std::string& description,
                                     double amount)
    : Transaction(id, date, description, amount) {}

TransactionType IncomeTransaction::getType() const { return INCOME; }
double IncomeTransaction::signedAmount() const { return getAmount(); }

ExpenseTransaction::ExpenseTransaction(const std::string& id,
                                       const std::string& date,
                                       const std::string& description,
                                       double amount)
    : Transaction(id, date, description, amount) {}

TransactionType ExpenseTransaction::getType() const { return EXPENSE; }
double ExpenseTransaction::signedAmount() const { return -getAmount(); }

} // namespace finance
