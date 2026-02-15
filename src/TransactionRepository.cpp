#include "TransactionRepository.hpp"

#include <cstdlib>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace finance {

namespace {
std::vector<std::string> splitSemicolon(const std::string& line) {
    std::vector<std::string> out;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, ';')) {
        out.push_back(item);
    }
    return out;
}
} // namespace

void TransactionRepository::saveToFile(const std::string& path, const BankAccount& account) {
    std::ofstream out(path.c_str());
    if (!out) {
        throw std::runtime_error("Impossibile aprire file in scrittura: " + path);
    }

    out << "id;date;description;amount;type\n";
    const std::vector< std::unique_ptr<Transaction> >& txs = account.getTransactions();
    for (size_t i = 0; i < txs.size(); ++i) {
        out << txs[i]->getId() << ";"
            << txs[i]->getDate() << ";"
            << txs[i]->getDescription() << ";"
            << txs[i]->getAmount() << ";"
            << transactionTypeToString(txs[i]->getType()) << "\n";
    }
}

BankAccount TransactionRepository::loadFromFile(const std::string& path) {
    std::ifstream in(path.c_str());
    if (!in) {
        throw std::runtime_error("Impossibile aprire file in lettura: " + path);
    }

    BankAccount account;
    std::string line;

    if (!std::getline(in, line)) {
        return account;
    }

    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }

        std::vector<std::string> fields = splitSemicolon(line);
        if (fields.size() != 5) {
            throw std::runtime_error("Riga CSV non valida");
        }

        const std::string& id = fields[0];
        const std::string& date = fields[1];
        const std::string& description = fields[2];
        const double amount = std::atof(fields[3].c_str());
        TransactionType type = transactionTypeFromString(fields[4]);

        if (type == INCOME) {
            account.addIncome(id, date, description, amount);
        } else {
            account.addExpense(id, date, description, amount);
        }
    }

    return account;
}

} // namespace finance
