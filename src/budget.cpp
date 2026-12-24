#include "../include/budget.h"
#include <iostream>
#include <iomanip>
#include <map>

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

double BudgetTracker::averagePerPerson(int memberCount) const {
    if (memberCount <= 0) {
        return 0.0;
    }
    return totalAmount() / static_cast<double>(memberCount);
}

void BudgetTracker::printBalances(int memberCount) const {
    if (memberCount <= 0) {
        return;
    }

    std::map<std::string, double> paidByMember;
    for (const auto& e : expenses) {
        paidByMember[e.payer] += e.amount;
    }

    double share = averagePerPerson(memberCount);
    std::cout << "\n--- Balanca (mesatarja: "
              << std::fixed << std::setprecision(2)
              << share << " EUR / person) ---\n";

    for (const auto& entry : paidByMember) {
        const std::string& person = entry.first;
        double paid = entry.second;
        double diff = paid - share;
        std::cout << "- " << person << ": pagoi "
                  << std::fixed << std::setprecision(2) << paid
                  << " EUR | balanca: "
                  << (diff >= 0 ? "+" : "") << diff << " EUR\n";
    }
}