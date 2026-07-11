# MoneyMate - Budget Tracker in C

MoneyMate is a console-based personal finance management system built in C.
It allows users to track income and expenses, set category budgets, visualize spending patterns, and receive basic financial advice.

The project demonstrates core C programming concepts including structures, arrays, pointers, file handling, and modular programming.

---

## Features

### User Management
- User sign-up and login system
- Password-based authentication
- Stores user data using file handling

### Transaction Management
- Add income and expense transactions
- Categorize expenses into:
  - Food
  - Travel
  - Bills
  - Grocery
  - Clothes
  - Health
  - School
  - Fun
  - Self
  - Rent
  - Medical
  - Other

### Expense Analysis
- View all financial records
- Filter records by month and year
- Calculate:
  - Total income
  - Total expenses
  - Current balance

### Expense Visualization
- Generates a monthly expense graph using ASCII characters
- Helps users understand spending patterns

### Budget Management
- Set spending limits for different categories
- Alerts users when expenses exceed budgets

### Financial Advice
- Provides saving feedback based on income-to-expense ratio
- Includes a visual "MoneyMate Tree" saving system

### Customization
- Windows console color customization

---

## Technologies Used

- C Programming Language
- Standard C Libraries:
  - stdio.h
  - stdlib.h
  - string.h

Programming concepts implemented:
- Structures
- Arrays
- Pointers
- Functions
- File handling
- Conditional statements
- Loops

---

---

## How to Run

### Using GCC

Compile:

```bash
gcc main.c -o MoneyMate
```

Run:

```bash
./MoneyMate
```

Windows
MoneyMate.exe
Example Output
$ Welcome to MoneyMate! $

1. Sign-up
2. Login

*********************************
$ MoneyMate Budget Tracker $
*********************************

1. Add a Transaction
2. View Records
3. View Monthly Records
4. Expense Graph
5. Financial Advice
6. Set Budgets
7. Customize Colors
8. Exit
Future Improvements
Password encryption/hashing
Graphical user interface (GUI)
Export reports as PDF
Database integration
Advanced financial analytics
Mobile application version
Learning Outcomes

Through this project, I practiced:

Designing a structured C application
Managing persistent data using files
Creating modular programs using functions
Applying data structures to solve real-world problems
