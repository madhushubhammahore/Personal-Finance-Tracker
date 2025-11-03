#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// Abstract base class
class Transaction {
protected:
    string date;
    double amount;
    string category;
public:
    Transaction(string d, double a, string c) : date(d), amount(a), category(c) {}
    virtual void display() const = 0; // Pure virtual function
    virtual double getAmount() const { return amount; }
    virtual string getCategory() const { return category; }
    virtual string getDate() const { return date; }
    virtual ~Transaction() {}
};

// Derived class: Income
class Income : public Transaction {
public:
    Income(string d, double a, string c) : Transaction(d, a, c) {}
    void display() const override {
        cout << "[Income] " << setw(10) << date << " | Category: " 
             << setw(10) << category << " | Amount: +" << amount << endl;
    }
};

// Derived class: Expense
class Expense : public Transaction {
public:
    Expense(string d, double a, string c) : Transaction(d, a, c) {}
    void display() const override {
        cout << "[Expense] " << setw(9) << date << " | Category: " 
             << setw(10) << category << " | Amount: -" << amount << endl;
    }
};

// Budget class demonstrating encapsulation
class Budget {
private:
    double limit;
public:
    Budget(double l = 0.0) : limit(l) {}
    void setLimit(double l) { limit = l; }
    double getLimit() const { return limit; }
};

// Personal Finance Tracker
class FinanceTracker {
private:
    vector<Transaction*> transactions;
    Budget monthlyBudget;
public:
    void setBudget(double amount) {
        monthlyBudget.setLimit(amount);
        cout << "Monthly budget set to: " << amount << endl;
    }

    void addIncome(string date, double amount, string category) {
        transactions.push_back(new Income(date, amount, category));
    }

    void addExpense(string date, double amount, string category) {
        transactions.push_back(new Expense(date, amount, category));
    }

    void showAllTransactions() const {
        cout << "\n--- Transaction History ---\n";
        for (auto t : transactions)
            t->display();
    }

    void generateSummary() const {
        double totalIncome = 0, totalExpense = 0;
        for (auto t : transactions) {
            if (dynamic_cast<const Income*>(t))
                totalIncome += t->getAmount();
            else if (dynamic_cast<const Expense*>(t))
                totalExpense += t->getAmount();
        }

        double balance = totalIncome - totalExpense;
        cout << "\n--- Monthly Summary ---\n";
        cout << "Total Income  : " << totalIncome << endl;
        cout << "Total Expense : " << totalExpense << endl;
        cout << "Remaining Bal : " << balance << endl;
        cout << "Budget Limit  : " << monthlyBudget.getLimit() << endl;

        if (monthlyBudget.getLimit() > 0) {
            if (totalExpense > monthlyBudget.getLimit())
                cout << "You exceeded your budget by " 
                     << totalExpense - monthlyBudget.getLimit() << "!\n";
            else
                cout << "You are within the budget by " 
                     << monthlyBudget.getLimit() - totalExpense << ".\n";
        }
    }

    ~FinanceTracker() {
        for (auto t : transactions)
            delete t;
    }
};

// Main Function
int main() {
    FinanceTracker tracker;
    tracker.setBudget(2000);

    tracker.addIncome("2025-11-01", 3000, "Salary");
    tracker.addExpense("2025-11-02", 500, "Groceries");
    tracker.addExpense("2025-11-03", 1200, "Rent");
    tracker.addExpense("2025-11-05", 400, "Shopping");

    tracker.showAllTransactions();
    tracker.generateSummary();

    return 0;
}
