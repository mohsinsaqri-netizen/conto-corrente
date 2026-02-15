#ifndef TRANSACTION_HPP
#define TRANSACTION_HPP

#include <string>

namespace finance {

enum TransactionType { INCOME, EXPENSE };

std::string transactionTypeToString(TransactionType type);
TransactionType transactionTypeFromString(const std::string& value);

class Transaction {
public:
    Transaction(const std::string& id,
                const std::string& date,
                const std::string& description,
                double amount);
    virtual ~Transaction() {}

    std::string getId() const;
    std::string getDate() const;
    std::string getDescription() const;
    double getAmount() const;

    virtual TransactionType getType() const = 0;
    virtual double signedAmount() const = 0;

protected:
    void validate() const;

private:
    std::string id_;
    std::string date_;
    std::string description_;
    double amount_;
};

class IncomeTransaction : public Transaction {
public:
    IncomeTransaction(const std::string& id,
                      const std::string& date,
                      const std::string& description,
                      double amount);

    virtual TransactionType getType() const;
    virtual double signedAmount() const;
};

class ExpenseTransaction : public Transaction {
public:
    ExpenseTransaction(const std::string& id,
                       const std::string& date,
                       const std::string& description,
                       double amount);

    virtual TransactionType getType() const;
    virtual double signedAmount() const;
};

} // namespace finance

#endif
