#pragma once
#include <iostream>
#include <string>
class clsPerson
{
private:
    std::string _FirstName;
    std::string _LastName;
    std::string _Email;
    std::string _Phone;

public:
    clsPerson(const std::string &firstName, const std::string &lastName,
              const std::string &email, const std::string &phone)
        : _FirstName(firstName), _LastName(lastName),
          _Email(email), _Phone(phone) {}
    clsPerson() : _FirstName(""), _LastName(""),
                  _Email(""), _Phone("") {}
    void SetFirstName(const std::string &firstName)
    {
        _FirstName = firstName;
    }
    void SetLastName(const std::string &lastName)
    {
        _LastName = lastName;
    }
    void SetEmail(const std::string &email)
    {
        _Email = email;
    }
    void SetPhone(const std::string &phone)
    {
        _Phone = phone;
    }
    const std::string &FirstName() const
    {
        return _FirstName;
    }
    const std::string &LastName() const
    {
        return _LastName;
    }
    const std::string &Email() const
    {
        return _Email;
    }
    const std::string &Phone() const
    {
        return _Phone;
    }
    std::string FullName() const
    {
        return (FirstName() + ' ' + LastName());
    }
    void Print() const
    {
        std::cout << "\n--------- Person Card --------------------"
                  << "\nFirst Name : " << FirstName()
                  << "\nLast Name  : " << LastName()
                  << "\nFull Name  : " << FullName()
                  << "\nPhone      : " << Phone()
                  << "\nEmail      : " << Email()
                  << "\n------------------------------------------\n";
    }
    virtual ~clsPerson() = default;
};