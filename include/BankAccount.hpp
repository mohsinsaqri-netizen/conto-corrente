#ifndef BANK_ACCOUNT_HPP
#define BANK_ACCOUNT_HPP

#include "Transaction.hpp"
#include <memory>
#include <string>
#include <vector>

namespace finance {

class BankAccount {
public:
    void addIncome(const std::string& id,
                   const std::string& date,
                   const std::string& description,
                   double amount);

    void addExpense(const std::string& id,
                    const std::string& date,
                    const std::string& description,
                    double amount);

    double getTotalIncome() const;
    double getTotalExpense() const;
    double getBalance() const;

    const std::vector< std::unique_ptr<Transaction> >& getTransactions() const;

private:
    std::vector< std::unique_ptr<Transaction> > transactions_;
};

} // namespace finance

#endif
