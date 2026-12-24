#include "../include/budget.h"
#include <iostream>

int main() {
    BudgetTracker tracker;
    tracker.addExpense("Ardit", "Hosting", 12.50);
    tracker.addExpense("Era", "Domen", 9.00);

    tracker.addExpenseValidated("Ardit", "Server", 5.50);
    tracker.printExpensesByPayer("Ardit");
    
    tracker.printSummary();
    return 0;
}
