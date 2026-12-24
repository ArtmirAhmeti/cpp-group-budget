#include "../include/budget.h"
#include <iostream>
#include <iomanip>

void BudgetTracker::addExpense(const std::string& payer, const std::string& title, double amount) {
    expenses.push_back({payer, title, amount});
}

double BudgetTracker::totalAmount() const {
    double sum = 0.0;
    for (const auto& e : expenses) {
        sum += e.amount;
    }
    return sum;
}

void BudgetTracker::printSummary() const {
    std::cout << "\n--- Permbledhja e shpenzimeve ---\n";
    for (const auto& e : expenses) {
        std::cout << "- " << e.payer << ": " << e.title
                  << " (" << std::fixed << std::setprecision(2) << e.amount << " EUR)\n";
    }
    std::cout << "Totali: " << std::fixed << std::setprecision(2) << totalAmount() << " EUR\n";
}
