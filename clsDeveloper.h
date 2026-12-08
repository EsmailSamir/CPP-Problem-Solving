#pragma once
#include <iostream>
#include "clsEmployee.h"
using namespace std;
class clsDeveloper : public clsEmployee
{
private:
    string _MainProgrammingLanguage;

public:
    clsDeveloper(const string &id, const string &firstName,
                 const string &lastName, const string &email,
                 const string &phone, const string &title,
                 const double salary, const string &department,
                 const string &mainProgrammingLanguage)
        : clsEmployee(id, firstName, lastName, email,
                      phone, title, salary, department),
          _MainProgrammingLanguage(mainProgrammingLanguage) {}

    void SetMainProgrammingLanguage(const string &mainProgrammingLanguage)
    {
        _MainProgrammingLanguage = mainProgrammingLanguage;
    }
    string MainProgrammingLanguage() const
    {
        return _MainProgrammingLanguage;
    }

    void PrintInfo() const
    {
        clsEmployee::PrintInfo();
        cout << "\nMainPrLang : " << MainProgrammingLanguage()
             << "\n----------------------------------------------";
    }
};