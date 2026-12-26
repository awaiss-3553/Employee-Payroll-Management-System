# Employee Payroll Management System (C++ OOP)

A menu-driven C++ console application for managing employee records, employment categories, salary slips, and persistent payroll data without templates or exception handling.

## Features
- Add Full-Time, Part-Time, and Contract employees with input validation
- Display all employee records and search by ID
- Toggle active/inactive status and delete records
- Generate active payroll summary reports
- Automatic load on startup and save to `payroll_data.txt`

## OOP Concepts Implemented
- **Encapsulation:** Private/protected attributes with getters, setters, and `cin` validation
- **Inheritance & Polymorphism:** `Employee` base class with `FullTimeEmployee`, `PartTimeEmployee`, and `ContractEmployee` using virtual methods (`calculateGrossPay()`, `calculateDeductions()`, `displayDetails()`, `serialize()`)
- **Composition:** `Employee` owns a `SalarySlip` object
- **Aggregation:** `Employee` holds a non-owning `Department*` pointer
- **Arrays of Objects & Static Member:** Fixed-capacity `Department` and `Employee*` arrays plus `Employee::totalEmployees`
- **File Handling:** Text-based persistence via `ifstream` and `ofstream`

## Build & Run
```bash
g++ -std=c++17 -Wall -Wextra payroll_system.cpp -o payroll_system
./payroll_system
