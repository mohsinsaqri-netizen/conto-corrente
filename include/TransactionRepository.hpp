#ifndef TRANSACTION_REPOSITORY_HPP
#define TRANSACTION_REPOSITORY_HPP

#include "BankAccount.hpp"
#include <string>

namespace finance {

class TransactionRepository {
public:
    static void saveToFile(const std::string& path, const BankAccount& account);
    static BankAccount loadFromFile(const std::string& path);
};

} // namespace finance

#endif
