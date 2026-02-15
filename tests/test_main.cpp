#include "BankAccount.hpp"
#include "TransactionRepository.hpp"

#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace finance;

namespace {

void expect(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void testTransactionValidationAndType() {
    IncomeTransaction income("I1", "2026-01-01", "Stipendio", 1000.0);
    ExpenseTransaction expense("E1", "2026-01-02", "Affitto", 400.0);

    expect(income.getType() == INCOME, "Tipo entrata errato");
    expect(expense.getType() == EXPENSE, "Tipo uscita errato");
    expect(income.signedAmount() == 1000.0, "signedAmount entrata errato");
    expect(expense.signedAmount() == -400.0, "signedAmount uscita errato");

    bool thrown = false;
    try {
        IncomeTransaction bad("", "2026-01-01", "bad", 10.0);
        (void)bad;
    } catch (const std::invalid_argument&) {
        thrown = true;
    }
    expect(thrown, "Manca eccezione su ID vuoto");
}

void testBankAccountTotals() {
    BankAccount account;
    account.addIncome("I1", "2026-01-01", "Stipendio", 1200.0);
    account.addExpense("E1", "2026-01-02", "Affitto", 500.0);
    account.addExpense("E2", "2026-01-03", "Spesa", 200.0);

    expect(account.getTotalIncome() == 1200.0, "Totale entrate errato");
    expect(account.getTotalExpense() == 700.0, "Totale uscite errato");
    expect(account.getBalance() == 500.0, "Saldo errato");
}

void testRepositoryRoundtrip() {
    BankAccount original;
    original.addIncome("I1", "2026-01-10", "Stipendio", 1000.0);
    original.addExpense("E1", "2026-01-11", "Bollette", 150.0);

    const std::string path = "test_transactions.csv";
    TransactionRepository::saveToFile(path, original);

    BankAccount loaded = TransactionRepository::loadFromFile(path);

    expect(loaded.getTransactions().size() == 2, "Dimensione transazioni errata dopo load");
    expect(loaded.getBalance() == 850.0, "Saldo errato dopo roundtrip");

    std::remove(path.c_str());
}

} // namespace

int main() {
    int failures = 0;

    try {
        testTransactionValidationAndType();
        std::cout << "[PASS] testTransactionValidationAndType\n";
    } catch (const std::exception& ex) {
        ++failures;
        std::cout << "[FAIL] testTransactionValidationAndType: " << ex.what() << "\n";
    }

    try {
        testBankAccountTotals();
        std::cout << "[PASS] testBankAccountTotals\n";
    } catch (const std::exception& ex) {
        ++failures;
        std::cout << "[FAIL] testBankAccountTotals: " << ex.what() << "\n";
    }

    try {
        testRepositoryRoundtrip();
        std::cout << "[PASS] testRepositoryRoundtrip\n";
    } catch (const std::exception& ex) {
        ++failures;
        std::cout << "[FAIL] testRepositoryRoundtrip: " << ex.what() << "\n";
    }

    if (failures == 0) {
        std::cout << "Tutti i test passati.\n";
        return 0;
    }

    std::cout << "Test falliti: " << failures << "\n";
    return 1;
}
