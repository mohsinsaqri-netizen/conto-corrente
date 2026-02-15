#include "BankAccount.hpp"

namespace finance {

void BankAccount::addIncome(const std::string& id,
                            const std::string& date,
                            const std::string& description,
                            double amount) {
    transactions_.push_back(std::unique_ptr<Transaction>(
        new IncomeTransaction(id, date, description, amount)));
}

void BankAccount::addExpense(const std::string& id,
                             const std::string& date,
                             const std::string& description,
                             double amount) {
    transactions_.push_back(std::unique_ptr<Transaction>(
        new ExpenseTransaction(id, date, description, amount)));
}

double BankAccount::getTotalIncome() const {
    double total = 0.0;
    for (size_t i = 0; i < transactions_.size(); ++i) {
        if (transactions_[i]->getType() == INCOME) {
            total += transactions_[i]->getAmount();
        }
    }
    return total;
}

double BankAccount::getTotalExpense() const {
    double total = 0.0;
    for (size_t i = 0; i < transactions_.size(); ++i) {
        if (transactions_[i]->getType() == EXPENSE) {
            total += transactions_[i]->getAmount();
        }
    }
    return total;
}

double BankAccount::getBalance() const {
    double balance = 0.0;
    for (size_t i = 0; i < transactions_.size(); ++i) {
        balance += transactions_[i]->signedAmount();
    }
    return balance;
}

const std::vector< std::unique_ptr<Transaction> >& BankAccount::getTransactions() const {
    return transactions_;
}

} // namespace finance
