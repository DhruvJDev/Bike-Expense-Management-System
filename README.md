# Bike Expense Management (C++)

This project is a command-line Bike Expense Management system written in C++.
It lets you store and view bike-related expenses and calculate the total amount spent.

## Features

- Add expenses by category:
  - Fuel
  - Service
  - Repair
- Store expense details:
  - Date
  - Amount
  - Description
- View all saved expenses
- Calculate total expense
- Input validation for:
  - Menu choices
  - Positive expense amounts

## Program Flow

Main menu:

1. Add Expense
2. Show Expenses
3. Total Expense
4. Exit

When adding an expense, you select a type (Fuel, Service, Repair), then enter date, amount, and description.

## OOP Design

- `Expense` (base class)
  - Common fields: `date`, `amount`, `description`
  - Virtual methods: `display()`, `getType()`
- Derived classes:
  - `FuelExpense`
  - `ServiceExpense`
  - `RepairExpense`
- `BikeManager`
  - Stores expenses using `vector<unique_ptr<Expense>>`
  - Handles add, display, and total operations

## File

- `mini.cpp` - Complete source code for the project

## Build and Run

From the `mini-project` folder:

```bash
g++ -std=c++17 mini.cpp -o mini
./mini
```

On macOS with clang++:

```bash
clang++ -std=c++17 mini.cpp -o mini
./mini
```

## Example Use

- Choose `1` to add an expense
- Choose expense type (`1`, `2`, or `3`)
- Enter date, amount, and description
- Choose `2` to view all expenses
- Choose `3` to view total expense
- Choose `4` to exit
