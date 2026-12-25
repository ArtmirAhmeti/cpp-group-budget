#include "../include/budget.h"
#include <iostream>

int main() {
    BudgetTracker tracker;
    tracker.addExpense("Ardit", "Hosting", 12.50);
    tracker.addExpense("Era", "Domen", 9.00);

    tracker.addExpenseValidated("Ardit", "Server", 5.50);
    tracker.printExpensesByPayer("Ardit");
    
    tracker.printSummary();
    tracker.printBalances(4);

    if (tracker.exportToCsv("expenses.csv")) {
    std::cout << "Eksporti ne expenses.csv u krye me sukses.\n";
} else {
    std::cout << "Gabim gjate eksportimit ne expenses.csv.\n";
}

    return 0;
}
