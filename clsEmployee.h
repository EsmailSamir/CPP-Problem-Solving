#pragma once
#include <iostream>
#include "clsPerson.h"
using namespace std;

class clsEmployee : public clsPerson
{
private:
    string _Title;
    double _Salary;
    string _Department;

public:
    clsEmployee(const string &id, const string &firstName,
                const string &lastName, const string &email,
                const string &phone, const string &title,
                const double salary, const string &department)
        : clsPerson(firstName, lastName, email, phone),
          _Title(title), _Salary(salary), _Department(department) {}
    void SetTitle(const string &title)
    {
        _Title = title;
    }
    string Title() const
    {
        return _Title;
    }
    void SetSalary(const double salary)
    {
        _Salary = salary;
    }
    double Salary() const
    {
        return _Salary;
    }
    void SetDepartment(const string &department)
    {
        _Department = department;
    }
    string Department() const
    {
        return _Department;
    }
    void PrintInfo() const
    {
        cout << "\nTitle      : " << Title()
             << "\nSalary     : " << Salary()
             << "\nDepartment : " << Department()
             << "\n----------------------------------------------";
    }
};