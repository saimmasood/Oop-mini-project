#include <iostream>
#include <string>
using namespace std;


class SalaryDetails {
private:
    float basicSalary;
    float hourlyRate;
    float allowance;
    float deduction;
    float netSalary;

public:
    SalaryDetails() {
        basicSalary = 0;
        hourlyRate = 0;
        allowance = 0;
        deduction = 0;
        netSalary = 0;
    }

    // Setters
    void setBasicSalary(float b) {
        basicSalary = b;
    }
    void setHourlyRate(float r) {
        hourlyRate = r;
    }
    void setAllowance(float a) {
        allowance = a;
    }
    void setDeduction(float d) {
        deduction = d;
    }

    // Getters
    float getBasicSalary() const {
        return basicSalary;
    }
    float getHourlyRate() const {
        return hourlyRate;
    }
    float getAllowance() const {
        return allowance;
    }
    float getDeduction() const {
        return deduction;
    }

    float getNetSalary() const {
        return netSalary;
    }

    // Calculating Net Salary
    void calculateNetSalary(float grossSalary) {

        netSalary = grossSalary + allowance - deduction;

        if (netSalary < 0) {
            netSalary = 0;
        }
    }
};


// Abstract Employee Class

class Employee {

protected:
    int employeeID;
    string employeeName;
    string designation;
    SalaryDetails salary;
    bool salaryCalculated;

public:
    Employee(int id = 0, string n = "", string d = "") {
        employeeID = id;
        employeeName = n;
        designation = d;
        salaryCalculated = false;
    }


    int getID() const {
        return employeeID;
    }

    bool isSalaryCalculated() const {
        return salaryCalculated;
    }

    virtual void calculateSalary() = 0;

    virtual void displayEmployeeInfo() {
        cout << "ID: " << employeeID << endl;
        cout << "Name: " << employeeName << endl;
        cout << "Designation: " << designation << endl;
    }

    virtual void generatePayslip() {

        if (!salaryCalculated) {
            cout << "Salary not calculated yet.\n";
            return;
        }

        displayEmployeeInfo();
        cout << "Allowance: " << salary.getAllowance() << endl;
        cout << "Deduction: " << salary.getDeduction() << endl;
        cout << "Net Salary: " << salary.getNetSalary() << endl;
    }

    virtual ~Employee() {

    }
};


// FullTimeEmployee Class

class FullTimeEmployee : public Employee {

private:
    float monthlySalary;

public:
    FullTimeEmployee(int id, string name, string desig, float salaryInput)
        : Employee(id, name, desig) {

        monthlySalary = salaryInput;
        salary.setBasicSalary(salaryInput);
    }

    void calculateSalary() {
        float allowance = monthlySalary * 0.10f; // 10%
        float deduction = monthlySalary * 0.05f; // 5%

        salary.setAllowance(allowance);
        salary.setDeduction(deduction);
        salary.calculateNetSalary(monthlySalary);

        salaryCalculated = true;
    }

    void displayEmployeeInfo() {

        Employee::displayEmployeeInfo();
        cout << "Type: Full-Time Employee" << endl;
        if (salaryCalculated)
            cout << "Net Salary: " << salary.getNetSalary() << endl;
    }
};


// PartTimeEmployee Class

class PartTimeEmployee : public Employee {
private:
    int hoursWorked;
    float ratePerHour;

public:
    PartTimeEmployee(int id, string name, string desig, int hours, float rate)
        : Employee(id, name, desig) {

        hoursWorked = hours;
        ratePerHour = rate;
        salary.setHourlyRate(rate);
    }

    void calculateSalary() {
        float grossSalary = hoursWorked * ratePerHour;
        float deduction = grossSalary * 0.03f; // 3%

        salary.setAllowance(0);
        salary.setDeduction(deduction);
        salary.calculateNetSalary(grossSalary);

        salaryCalculated = true;
    }

    void displayEmployeeInfo() {

        Employee::displayEmployeeInfo();
        cout << "Type: Part-Time Employee" << endl;

        if (salaryCalculated) {
            cout << "Net Salary: " << salary.getNetSalary() << endl;
        }
    }
};



bool isDuplicateID(Employee** empList, int count, int id) {
    for (int i = 0; i < count; i++) {
        if (empList[i]->getID() == id)
            return true;
    }
    return false;
}

int findEmployeeIndex(Employee** empList, int count, int id) {
    for (int i = 0; i < count; i++) {
        if (empList[i]->getID() == id)
            return i;
    }
    return -1;
}




int main() {
    const int MAX_EMPLOYEES = 50;
    Employee* employees[MAX_EMPLOYEES];
    int employeeCount = 0;
    int choice;

    while (1) {

        cout << "\n===== Payroll Management System =====\n";
        cout << "1. Add Full-Time Employee\n";
        cout << "2. Add Part-Time Employee\n";
        cout << "3. Calculate Salary of All Employees\n";
        cout << "4. Display All Employees\n";
        cout << "5. Generate Payslip\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;


        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Enter a number (1–6).\n";
            continue;
        }

        switch (choice) {

        case 1:
        case 2: {
            if (employeeCount >= MAX_EMPLOYEES) {
                cout << "Employee limit reached.\n";
                break;
            }

            int id;
            string name, desig;

            cout << "Enter Employee ID: ";
            cin >> id;

            if (isDuplicateID(employees, employeeCount, id)) {
                cout << "Duplicate Employee ID.\n";
                break;
            }

            cout << "Enter Name: ";
            cin.ignore();
            getline(cin, name);

            cout << "Enter Designation: ";
            getline(cin, desig);

            if (choice == 1) {
                float salary;
                cout << "Enter Monthly Salary: ";
                cin >> salary;

                if (salary < 0) {
                    cout << "Invalid salary.\n";
                    break;
                }

                employees[employeeCount++] =
                    new FullTimeEmployee(id, name, desig, salary);
            }
            else {
                int hours;
                float rate;

                cout << "Enter Hours Worked: ";
                cin >> hours;
                cout << "Enter Hourly Rate: ";
                cin >> rate;

                if (hours < 0 || rate < 0) {
                    cout << "Invalid input.\n";
                    break;
                }

                employees[employeeCount++] =
                    new PartTimeEmployee(id, name, desig, hours, rate);
            }
            break;
        }

        case 3:
            if (employeeCount == 0) {
                cout << "No employees found.\n";
                break;
            }

            for (int i = 0; i < employeeCount; i++)
                employees[i]->calculateSalary();

            cout << "Salary calculated for all employees.\n";
            break;

        case 4:
            if (employeeCount == 0) {
                cout << "No employees to display.\n";
                break;
            }

            for (int i = 0; i < employeeCount; i++) {
                cout << "\n----------------\n";
                employees[i]->displayEmployeeInfo();
            }
            break;

        case 5: {
            int id;
            cout << "Enter Employee ID: ";
            cin >> id;

            int index = findEmployeeIndex(employees, employeeCount, id);
            if (index == -1) {
                cout << "Employee not found.\n";
                break;
            }

            employees[index]->generatePayslip();
            break;
        }

        case 6:
            cout << "Exiting system...\n";
            goto exitProgram;

        default:
            cout << "Invalid menu choice.\n";
        }
    }

exitProgram:


    for (int i = 0; i < employeeCount; i++)
        delete employees[i];

    system("pause");
    return 0;
}