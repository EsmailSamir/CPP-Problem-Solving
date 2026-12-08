#include <iostream>
#include <limits>
#include "../clsBankClient.h"
using namespace std;
string readAccountNum()
{
    string accNum = "";
    cout << "Enter Client Account Number: ";
    getline(cin >> ws, accNum);
    return accNum;
}
void readClientInformation(clsBankClient &client)
{
    string firstName, lastName, phone, email, pinCode;
    float balance;
    cout << "Enter Updated First Name: ";
    getline(cin >> ws, firstName);
    client.SetFirstName(firstName);
    cout << "Enter Updated Last Name: ";
    getline(cin, lastName);
    client.SetLastName(lastName);
    cout << "Enter Updated Phone: ";
    getline(cin, phone);
    client.SetPhone(phone);
    cout << "Enter Updated Email: ";
    getline(cin, email);
    client.SetEmail(email);
    cout << "Enter Updated PIN: ";
    getline(cin, pinCode);
    client.SetPinCode(pinCode);
    cout << "Enter Updated Balance: ";
    cin >> balance;
    while (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Updated Balance: ";
        cin >> balance;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    client.SetAccountBalance(balance);
}
void UpdateClient()
{
    string AccountNumber = readAccountNum();
    while (!clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "\nAccount Number Is Not Found, Choose Onther One.\n";
        AccountNumber = readAccountNum();
    }
    clsBankClient clientToUpdate = clsBankClient::Find(AccountNumber);
    clientToUpdate.Print();
    cout << "\n========== Update Client Info ===========\n";
    readClientInformation(clientToUpdate);
    clsBankClient::enSaveResults SaveResult;
    SaveResult = clientToUpdate.Save();
    switch (SaveResult)
    {
    case clsBankClient::enSaveResults::svSucceeded:
    {
        clientToUpdate.Print();
        cout << "\n==================================\n"
             << "Account Updated Successfully :-)\n";
        break;
    }
    case clsBankClient::enSaveResults::svFailEmptyObject:
    {
        cout << "\nError account was not saved because it's Empty";
        break;
    }
    }
}
int main()
{
    UpdateClient();
    return 0;
}