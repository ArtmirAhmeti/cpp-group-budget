#include "../include/budget.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <fstream>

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

bool BudgetTracker::addExpenseValidated(const std::string& payer, const std::string& title, double amount) {
    if (payer.empty() || title.empty() || amount <= 0.0) {
        std::cout << "Gabim: Te dhenat e shpenzimit jane te pavlefshme.\n";
        return false;
    }
    addExpense(payer, title, amount);
    return true;
}

void BudgetTracker::printExpensesByPayer(const std::string& payer) const {
    bool found = false;
    std::cout << "\n--- Shpenzimet per: " << payer << " ---\n";
    for (const auto& e : expenses) {
        if (e.payer == payer) {
            std::cout << "- " << e.title << " ("
                      << std::fixed << std::setprecision(2) << e.amount << " EUR)\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "Nuk ka shpenzime te regjistruara per kete person.\n";
    }
}

bool BudgetTracker::exportToCsv(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        return false;
    }

    out << "payer,title,amount\n";
    for (const auto& e : expenses) {
        out << e.payer << "," << e.title << ","
            << std::fixed << std::setprecision(2) << e.amount << "\n";
    }

    return true;
}