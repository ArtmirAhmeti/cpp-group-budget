#pragma once
#include <string>
#include <vector>

struct Expense {
    std::string payer;
    std::string title;
    double amount;
};

class BudgetTracker {
private:
    std::vector<Expense> expenses;

public:
    void addExpense(const std::string& payer, const std::string& title, double amount);
    double totalAmount() const;
    void printSummary() const;
<<<<<<< Updated upstream
=======
    double averagePerPerson(int memberCount) const;
    void printBalances(int memberCount) const;
    bool addExpenseValidated(const std::string& payer, const std::string& title, double amount);
    void printExpensesByPayer(const std::string& payer) const;
>>>>>>> Stashed changes
};
