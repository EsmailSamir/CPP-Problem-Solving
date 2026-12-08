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
    cout << "Enter First Name: ";
    getline(cin >> ws, firstName);
    client.SetFirstName(firstName);
    cout << "Enter Last Name: ";
    getline(cin, lastName);
    client.SetLastName(lastName);
    cout << "Enter Phone: ";
    getline(cin, phone);
    client.SetPhone(phone);
    cout << "Enter Email: ";
    getline(cin, email);
    client.SetEmail(email);
    cout << "Enter PIN: ";
    getline(cin, pinCode);
    client.SetPinCode(pinCode);
    cout << "Enter Balance: ";
    cin >> balance;
    while (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter Balance: ";
        cin >> balance;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    client.SetAccountBalance(balance);
}
void addNewClient()
{
    cout << "\n========== Add New Client Info ===========\n";
    string AccountNumber = readAccountNum();
    while (clsBankClient::IsClientExist(AccountNumber))
    {
        cout << "This Account Number Is Exist Already, Enter Another Number.\n";
        AccountNumber = readAccountNum();
    }
    clsBankClient newClient = clsBankClient::GetAddNewClientObject(AccountNumber);
    readClientInformation(newClient);
    clsBankClient::enSaveResults SaveResult;
    SaveResult = newClient.Save();
    switch (SaveResult)
    {
    case clsBankClient::enSaveResults::svSucceeded:
    {
        newClient.Print();
        cout << "\n==========================================================\n"
             << "New Client Account Added Successfully :-)\n";
        break;
    }
    case clsBankClient::enSaveResults::svFailEmptyObject:
    {
        cout << "\nError account was not saved because it's Empty.\n";
        break;
    }
    case clsBankClient::enSaveResults::svFaildAccNumIsExistAlready:
    {
        cout << "\nError account was not saved because it's Exist Already.\n";
        break;
    }
    default:
        cout << "\n\"Wrong\", Error File was not Opend.\n";
    }
}
int main()
{
    addNewClient();
    return 0;
}