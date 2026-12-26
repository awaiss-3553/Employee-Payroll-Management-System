#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

class Department {
private:
    int deptId;
    string deptName;

public:
    Department() : deptId(0), deptName("General") {}

    Department(int id, const string& name) : deptId(id), deptName(name) {}

    int getId() const { return deptId; }
    string getName() const { return deptName; }
};

class SalarySlip {
private:
    double grossPay;
    double deductions;
    double netPay;

public:
    SalarySlip() : grossPay(0.0), deductions(0.0), netPay(0.0) {}

    void setValues(double gross, double ded) {
        grossPay = gross;
        deductions = ded;
        netPay = gross - ded;
        if (netPay < 0.0) {
            netPay = 0.0;
        }
    }

    double getGrossPay() const { return grossPay; }
    double getDeductions() const { return deductions; }
    double getNetPay() const { return netPay; }
};

class Employee {
protected:
    int id;
    string name;
    Department* department; // Aggregation: Department can exist independently
    SalarySlip slip;        // Composition: SalarySlip belongs to Employee
    bool active;

public:
    static int totalEmployees;

    Employee() : id(0), name("Unknown"), department(nullptr), active(true) {
        totalEmployees++;
    }

    Employee(int empId, const string& empName, Department* dept)
        : id(empId), name(empName), department(dept), active(true) {
        totalEmployees++;
    }

    virtual ~Employee() {
        totalEmployees--;
    }

    int getId() const { return id; }
    string getName() const { return name; }
    bool isActive() const { return active; }
    void setActive(bool status) { active = status; }

    Department* getDepartment() const { return department; }
    void setDepartment(Department* dept) { department = dept; }

    const SalarySlip& getSlip() const { return slip; }

    virtual string getRole() const = 0;
    virtual double calculateGrossPay() const = 0;
    virtual double calculateDeductions() const = 0;

    void generatePayroll() {
        double gross = calculateGrossPay();
        double ded = calculateDeductions();
        slip.setValues(gross, ded);
    }

    virtual void displayDetails() const {
        cout << "ID: " << id
             << " | Name: " << name
             << " | Role: " << getRole()
             << " | Dept: " << (department ? department->getName() : "Unassigned")
             << " | Status: " << (active ? "Active" : "Inactive")
             << " | Net Pay: " << fixed << setprecision(2) << slip.getNetPay() << endl;
    }

    virtual string serialize() const = 0;
};

int Employee::totalEmployees = 0;

class FullTimeEmployee : public Employee {
private:
    double baseSalary;
    double allowance;

public:
    FullTimeEmployee(int empId, const string& empName, Department* dept, double base, double allow)
        : Employee(empId, empName, dept), baseSalary(base), allowance(allow) {
        generatePayroll();
    }

    string getRole() const override { return "Full-Time"; }

    double calculateGrossPay() const override {
        return baseSalary + allowance;
    }

    double calculateDeductions() const override {
        return calculateGrossPay() * 0.10;
    }

    string serialize() const override {
        return "FT|" + to_string(id) + "|" + name + "|" +
               to_string(department ? department->getId() : 0) + "|" +
               to_string(active ? 1 : 0) + "|" +
               to_string(baseSalary) + "|" + to_string(allowance);
    }
};

class PartTimeEmployee : public Employee {
private:
    double hourlyRate;
    int hoursWorked;

public:
    PartTimeEmployee(int empId, const string& empName, Department* dept, double rate, int hours)
        : Employee(empId, empName, dept), hourlyRate(rate), hoursWorked(hours) {
        generatePayroll();
    }

    string getRole() const override { return "Part-Time"; }

    double calculateGrossPay() const override {
        return hourlyRate * hoursWorked;
    }

    double calculateDeductions() const override {
        return calculateGrossPay() * 0.05;
    }

    string serialize() const override {
        return "PT|" + to_string(id) + "|" + name + "|" +
               to_string(department ? department->getId() : 0) + "|" +
               to_string(active ? 1 : 0) + "|" +
               to_string(hourlyRate) + "|" + to_string(hoursWorked);
    }
};

class ContractEmployee : public Employee {
private:
    double contractFee;
    double taxDeduction;

public:
    ContractEmployee(int empId, const string& empName, Department* dept, double fee, double tax)
        : Employee(empId, empName, dept), contractFee(fee), taxDeduction(tax) {
        generatePayroll();
    }

    string getRole() const override { return "Contract"; }

    double calculateGrossPay() const override {
        return contractFee;
    }

    double calculateDeductions() const override {
        return taxDeduction;
    }

    string serialize() const override {
        return "CT|" + to_string(id) + "|" + name + "|" +
               to_string(department ? department->getId() : 0) + "|" +
               to_string(active ? 1 : 0) + "|" +
               to_string(contractFee) + "|" + to_string(taxDeduction);
    }
};

class PayrollSystem {
private:
    static const int MAX_DEPTS = 10;
    static const int MAX_EMPS = 100;

    Department departments[MAX_DEPTS];
    int deptCount;

    Employee* employees[MAX_EMPS];
    int empCount;

    Department* findDepartmentById(int id) {
        for (int i = 0; i < deptCount; i++) {
            if (departments[i].getId() == id) {
                return &departments[i];
            }
        }
        return nullptr;
    }

    int findEmployeeIndexById(int id) const {
        for (int i = 0; i < empCount; i++) {
            if (employees[i] != nullptr && employees[i]->getId() == id) {
                return i;
            }
        }
        return -1;
    }

    int readInt(const string& prompt) const {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                cin.ignore(10000, '\n');
                return val;
            }
            cout << "Invalid integer. Try again.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    double readDouble(const string& prompt) const {
        double val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                cin.ignore(10000, '\n');
                return val;
            }
            cout << "Invalid number. Try again.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

public:
    PayrollSystem() : deptCount(0), empCount(0) {
        departments[deptCount++] = Department(1, "Engineering");
        departments[deptCount++] = Department(2, "Operations");
        departments[deptCount++] = Department(3, "Finance");
    }

    ~PayrollSystem() {
        for (int i = 0; i < empCount; i++) {
            delete employees[i];
            employees[i] = nullptr;
        }
    }

    void addEmployee() {
        if (empCount >= MAX_EMPS) {
            cout << "Employee storage full.\n";
            return;
        }

        int id = readInt("Enter Employee ID: ");
        if (id <= 0 || findEmployeeIndexById(id) != -1) {
            cout << "Invalid or duplicate ID.\n";
            return;
        }

        string name;
        cout << "Enter Name: ";
        getline(cin, name);
        if (name.empty()) {
            cout << "Name cannot be empty.\n";
            return;
        }

        cout << "Departments:\n";
        for (int i = 0; i < deptCount; i++) {
            cout << "  " << departments[i].getId() << ". " << departments[i].getName() << "\n";
        }
        int deptId = readInt("Select Department ID: ");
        Department* dept = findDepartmentById(deptId);
        if (dept == nullptr) {
            cout << "Department not found.\n";
            return;
        }

        cout << "Type: 1. Full-Time  2. Part-Time  3. Contract\n";
        int type = readInt("Choice: ");

        Employee* emp = nullptr;
        if (type == 1) {
            double base = readDouble("Base Salary: ");
            double allow = readDouble("Allowance: ");
            if (base < 0 || allow < 0) {
                cout << "Values cannot be negative.\n";
                return;
            }
            emp = new FullTimeEmployee(id, name, dept, base, allow);
        } else if (type == 2) {
            double rate = readDouble("Hourly Rate: ");
            int hours = readInt("Hours Worked: ");
            if (rate < 0 || hours < 0) {
                cout << "Values cannot be negative.\n";
                return;
            }
            emp = new PartTimeEmployee(id, name, dept, rate, hours);
        } else if (type == 3) {
            double fee = readDouble("Contract Fee: ");
            double tax = readDouble("Tax Deduction: ");
            if (fee < 0 || tax < 0) {
                cout << "Values cannot be negative.\n";
                return;
            }
            emp = new ContractEmployee(id, name, dept, fee, tax);
        } else {
            cout << "Invalid type.\n";
            return;
        }

        employees[empCount++] = emp;
        cout << "Employee added.\n";
    }

    void displayAll() const {
        if (empCount == 0) {
            cout << "No employee records found.\n";
            return;
        }
        for (int i = 0; i < empCount; i++) {
            employees[i]->displayDetails();
        }
    }

    void searchEmployee() const {
        int id = readInt("Enter Employee ID to search: ");
        int idx = findEmployeeIndexById(id);
        if (idx == -1) {
            cout << "Employee not found.\n";
            return;
        }
        employees[idx]->displayDetails();
    }

    void toggleStatus() {
        int id = readInt("Enter Employee ID: ");
        int idx = findEmployeeIndexById(id);
        if (idx == -1) {
            cout << "Employee not found.\n";
            return;
        }
        bool nextState = !employees[idx]->isActive();
        employees[idx]->setActive(nextState);
        cout << "Status updated to " << (nextState ? "Active" : "Inactive") << ".\n";
    }

    void deleteEmployee() {
        int id = readInt("Enter Employee ID to delete: ");
        int idx = findEmployeeIndexById(id);
        if (idx == -1) {
            cout << "Employee not found.\n";
            return;
        }
        delete employees[idx];
        for (int i = idx; i < empCount - 1; i++) {
            employees[i] = employees[i + 1];
        }
        employees[empCount - 1] = nullptr;
        empCount--;
        cout << "Employee deleted.\n";
    }

    void summaryReport() const {
        double totalNet = 0.0;
        int activeCount = 0;
        for (int i = 0; i < empCount; i++) {
            if (employees[i]->isActive()) {
                activeCount++;
                totalNet += employees[i]->getSlip().getNetPay();
            }
        }
        cout << "\n--- Payroll Summary ---\n";
        cout << "Total Records: " << empCount << "\n";
        cout << "Active Employees: " << activeCount << "\n";
        cout << "Active Net Payroll: " << fixed << setprecision(2) << totalNet << "\n";
    }

    void saveToFile(const string& filename = "payroll_data.txt") const {
        ofstream out(filename.c_str());
        if (!out) {
            cout << "Failed to open file for saving.\n";
            return;
        }
        out << empCount << "\n";
        for (int i = 0; i < empCount; i++) {
            out << employees[i]->serialize() << "\n";
        }
        out.close();
        cout << "Saved to " << filename << ".\n";
    }

    void loadFromFile(const string& filename = "payroll_data.txt") {
        ifstream in(filename.c_str());
        if (!in) {
            return;
        }

        for (int i = 0; i < empCount; i++) {
            delete employees[i];
            employees[i] = nullptr;
        }
        empCount = 0;

        int count = 0;
        if (!(in >> count)) {
            return;
        }
        in.ignore(10000, '\n');

        for (int i = 0; i < count && empCount < MAX_EMPS; i++) {
            string line;
            if (!getline(in, line)) {
                break;
            }

            string parts[7];
            int pIdx = 0;
            string current = "";
            for (size_t c = 0; c < line.size(); c++) {
                if (line[c] == '|') {
                    if (pIdx < 7) parts[pIdx++] = current;
                    current = "";
                } else {
                    current += line[c];
                }
            }
            if (pIdx < 7) parts[pIdx] = current;

            string type = parts[0];
            int id = stoi(parts[1]);
            string name = parts[2];
            int deptId = stoi(parts[3]);
            int activeFlag = stoi(parts[4]);
            double v1 = stod(parts[5]);
            double v2 = (type == "PT") ? stoi(parts[6]) : stod(parts[6]);

            Department* dept = findDepartmentById(deptId);
            Employee* emp = nullptr;

            if (type == "FT") {
                emp = new FullTimeEmployee(id, name, dept, v1, v2);
            } else if (type == "PT") {
                emp = new PartTimeEmployee(id, name, dept, v1, static_cast<int>(v2));
            } else if (type == "CT") {
                emp = new ContractEmployee(id, name, dept, v1, v2);
            }

            if (emp != nullptr) {
                emp->setActive(activeFlag == 1);
                employees[empCount++] = emp;
            }
        }
        in.close();
    }

    void run() {
        loadFromFile();
        while (true) {
            cout << "\n1. Add Employee\n"
                 << "2. Display All\n"
                 << "3. Search Employee\n"
                 << "4. Toggle Active Status\n"
                 << "5. Delete Employee\n"
                 << "6. Payroll Summary\n"
                 << "7. Save to File\n"
                 << "0. Exit\n";
            int choice = readInt("Choice: ");

            if (choice == 1) addEmployee();
            else if (choice == 2) displayAll();
            else if (choice == 3) searchEmployee();
            else if (choice == 4) toggleStatus();
            else if (choice == 5) deleteEmployee();
            else if (choice == 6) summaryReport();
            else if (choice == 7) saveToFile();
            else if (choice == 0) {
                saveToFile();
                break;
            } else {
                cout << "Invalid choice.\n";
            }
        }
    }
};

int main() {
    PayrollSystem system;
    system.run();
    return 0;
}
