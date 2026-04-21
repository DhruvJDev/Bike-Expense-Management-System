#include <iostream>
#include <iomanip>
#include <limits>
#include <memory>
#include <vector>
using namespace std;

// Base Class
class Expense
{
protected:
    string date;
    double amount;
    string description;

public:
    Expense(const string &d, double a, const string &desc) : date(d), amount(a), description(desc) {}

    virtual ~Expense() = default;

    virtual void display() const
    {
        cout << "Date: " << date << endl;
        cout << "Amount: " << fixed << setprecision(2) << amount << endl;
        cout << "Description: " << description << endl;
    }

    double getAmount() const
    {
        return amount;
    }

    virtual string getType() const
    {
        return "General";
    }
};

// Derived Classes
class FuelExpense : public Expense
{
public:
    FuelExpense(const string &d, double a, const string &desc) : Expense(d, a, desc) {}

    void display() const override
    {
        cout << "\n[Fuel Expense]\n";
        Expense::display();
    }

    string getType() const override
    {
        return "Fuel";
    }
};

class ServiceExpense : public Expense
{
public:
    ServiceExpense(const string &d, double a, const string &desc) : Expense(d, a, desc) {}

    void display() const override
    {
        cout << "\n[Service Expense]\n";
        Expense::display();
    }

    string getType() const override
    {
        return "Service";
    }
};

class RepairExpense : public Expense
{
public:
    RepairExpense(const string &d, double a, const string &desc) : Expense(d, a, desc) {}

    void display() const override
    {
        cout << "\n[Repair Expense]\n";
        Expense::display();
    }

    string getType() const override
    {
        return "Repair";
    }
};

// Main System
class BikeManager
{
    vector<unique_ptr<Expense>> expenses;

    int readMenuChoice(int min, int max)
    {
        int value;
        while (true)
        {
            if (cin >> value && value >= min && value <= max)
            {
                return value;
            }
            cout << "Invalid input. Enter a number between " << min << " and " << max << ": ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    double readPositiveAmount()
    {
        double value;
        while (true)
        {
            if (cin >> value && value > 0)
            {
                return value;
            }
            cout << "Invalid amount. Enter a positive number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

public:
    void addExpense()
    {
        int type;
        string date, desc;
        double amount;

        cout << "\n1. Fuel\n2. Service\n3. Repair\nChoose Type: ";
        type = readMenuChoice(1, 3);

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Date: ";
        getline(cin, date);

        cout << "Enter Amount: ";
        amount = readPositiveAmount();

        cout << "Enter Description: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, desc);

        if (type == 1)
        {
            expenses.push_back(make_unique<FuelExpense>(date, amount, desc));
        }
        else if (type == 2)
        {
            expenses.push_back(make_unique<ServiceExpense>(date, amount, desc));
        }
        else
        {
            expenses.push_back(make_unique<RepairExpense>(date, amount, desc));
        }

        cout << "Expense added successfully.\n";
    }

    void showExpenses() const
    {
        if (expenses.empty())
        {
            cout << "\nNo expenses found!\n";
            return;
        }

        for (const auto &e : expenses)
        {
            e->display();
        }
    }

    void totalExpense() const
    {
        double total = 0;
        for (const auto &e : expenses)
        {
            total += e->getAmount();
        }
        cout << "\nTotal Expense: " << fixed << setprecision(2) << total << endl;
    }
};

// Main Function
int main()
{
    BikeManager manager;
    int choice;

    while (true)
    {
        cout << "\n===== Bike Expense Management =====";
        cout << "\n1. Add Expense";
        cout << "\n2. Show Expenses";
        cout << "\n3. Total Expense";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            manager.addExpense();
            break;
        case 2:
            manager.showExpenses();
            break;
        case 3:
            manager.totalExpense();
            break;
        case 4:
            cout << "Exiting Bike Expense Management.\n";
            return 0;
        default:
            cout << "Invalid choice! Enter 1 to 4.\n";
        }
    }
}