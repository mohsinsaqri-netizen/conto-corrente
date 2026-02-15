#include "TransactionRepository.hpp"

#include <iostream>
#include <limits>
#include <string>

using namespace finance;

namespace {

void printMenu() {
    std::cout << "\n=== CONTO CORRENTE ===\n";
    std::cout << "1) Aggiungi entrata\n";
    std::cout << "2) Aggiungi uscita\n";
    std::cout << "3) Mostra saldo e totali\n";
    std::cout << "4) Mostra transazioni\n";
    std::cout << "5) Salva su CSV\n";
    std::cout << "6) Carica da CSV\n";
    std::cout << "0) Esci\n";
    std::cout << "Scelta: ";
}

std::string readText(const std::string& message) {
    std::cout << message;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

double readAmount() {
    while (true) {
        std::cout << "Importo (>0): ";
        double amount = 0.0;
        if (std::cin >> amount && amount > 0.0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return amount;
        }
        std::cout << "Valore non valido.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

} // namespace

int main() {
    BankAccount account;

    while (true) {
        try {
            printMenu();
            int choice = -1;

            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Scelta non valida.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            if (choice == 0) {
                break;
            }

            if (choice == 1 || choice == 2) {
                std::string id = readText("ID: ");
                std::string date = readText("Data (YYYY-MM-DD): ");
                std::string description = readText("Descrizione: ");
                double amount = readAmount();

                if (choice == 1) {
                    account.addIncome(id, date, description, amount);
                } else {
                    account.addExpense(id, date, description, amount);
                }

                std::cout << "Transazione aggiunta.\n";
            } else if (choice == 3) {
                std::cout << "Totale entrate: " << account.getTotalIncome() << "\n";
                std::cout << "Totale uscite: " << account.getTotalExpense() << "\n";
                std::cout << "Saldo: " << account.getBalance() << "\n";
            } else if (choice == 4) {
                const std::vector< std::unique_ptr<Transaction> >& txs = account.getTransactions();
                if (txs.empty()) {
                    std::cout << "Nessuna transazione.\n";
                }
                for (size_t i = 0; i < txs.size(); ++i) {
                    std::cout << txs[i]->getId() << " | "
                              << txs[i]->getDate() << " | "
                              << txs[i]->getDescription() << " | "
                              << txs[i]->getAmount() << " | "
                              << transactionTypeToString(txs[i]->getType()) << "\n";
                }
            } else if (choice == 5) {
                std::string path = readText("Percorso CSV (es. data/sample_transactions.csv): ");
                TransactionRepository::saveToFile(path, account);
                std::cout << "Salvataggio completato.\n";
            } else if (choice == 6) {
                std::string path = readText("Percorso CSV da caricare: ");
                account = TransactionRepository::loadFromFile(path);
                std::cout << "Caricamento completato.\n";
            } else {
                std::cout << "Scelta non valida.\n";
            }

        } catch (const std::exception& ex) {
            std::cout << "Errore: " << ex.what() << "\n";
        }
    }

    return 0;
}
