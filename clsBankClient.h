#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include "clsPerson.h"
using namespace std;
class clsBankClient : public clsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 2
    };
    enMode _Mode;
    string _AccountNumber;
    string _PinCode;
    float _AccountBalance;
    static constexpr const char *fileName = "../Clients.txt";
    static constexpr const char *separator = "#//#";
    static void _SplitLineToVector(vector<string> &vLineRecord,
                                   const string &lineRecord,
                                   const string &separator)
    {
        if (separator.empty())
        {
            vLineRecord.push_back(lineRecord);
            return;
        }
        string temp = "";
        for (size_t i = 0; i < lineRecord.length();)
        {
            if (lineRecord[i] != separator[0])
            {
                temp += lineRecord[i];
                i++;
            }
            else if (lineRecord[i] == separator[0] &&
                     (i + separator.length() <= lineRecord.length()))
            {
                bool same = true;
                size_t m = i;
                for (size_t k = 0; k < separator.length(); k++)
                {
                    if (lineRecord[m] != separator[k])
                    {
                        same = false;
                        break;
                    }
                    else
                        m++;
                }
                if (same)
                {
                    i += separator.length();
                    vLineRecord.push_back(temp);
                    temp.clear();
                }
                else
                {
                    temp += lineRecord[i];
                    i++;
                }
            }
            else
            {
                temp += lineRecord[i];
                i++;
            }
        }
        vLineRecord.push_back(temp);
    }
    static long long _SearchPositionObjectIn(const vector<clsBankClient> &vAccountsLine,
                                             const string &accNum)
    {
        size_t i = 0;
        for (; i < vAccountsLine.size(); i++)
        {
            if (vAccountsLine[i].AccountNumber() == accNum)
                return i;
        }
        return -1;
    }
    static clsBankClient _ConvertLineVectorToClassObject(
        const vector<string> &vLineRecord)
    {
        clsBankClient client;
        if (vLineRecord.size() >= 7)
        {
            client._Mode = enMode::UpdateMode;
            client.SetFirstName(vLineRecord[0]);
            client.SetLastName(vLineRecord[1]);
            client.SetEmail(vLineRecord[2]);
            client.SetPhone(vLineRecord[3]);
            client._AccountNumber = vLineRecord[4];
            client.SetPinCode(vLineRecord[5]);
            try
            {
                client.SetAccountBalance(stof(vLineRecord[6]));
            }
            catch (...)
            {
                client.SetAccountBalance(0);
            }
        }
        return client;
    }
    static clsBankClient _SearchInVector(const vector<clsBankClient> &vAccountsLine,
                                         const string &accNum)
    {
        for (const clsBankClient &client : vAccountsLine)
        {
            if (client.AccountNumber() == accNum)
                return client;
        }
        return clsBankClient();
    }

    static string _ConvertObjectClassToLine(const clsBankClient &object)
    {
        return object.FirstName() + separator +
               object.LastName() + separator +
               object.Email() + separator +
               object.Phone() + separator +
               object.AccountNumber() + separator +
               object.PinCode() + separator +
               to_string(object.AccountBalance()) + '\n';
    }
    static bool _AddNew(const clsBankClient &newClient)
    {
        fstream myFile;
        myFile.open(fileName, ios::out | ios::app);
        if (myFile.is_open())
        {
            myFile << _ConvertObjectClassToLine(newClient);
            myFile.close();
            return true;
        }
        return false;
    }
    static bool _ReFillFileFromNewVector(vector<clsBankClient> &vAccountsLine)
    {
        fstream myFile;
        myFile.open(fileName, ios::out);
        if (myFile.is_open())
        {
            for (const clsBankClient &client : vAccountsLine)
            {
                myFile << _ConvertObjectClassToLine(client);
            }
            myFile.close();
            return true;
        }
        return false;
    }

public:
    clsBankClient(const enMode Mode, const string &FirstName,
                  const string &LastName, const string &Email,
                  const string &Phone, const string &AccountNumber,
                  const string &PinCode,
                  const float AccountBalance)
        : clsPerson(FirstName, LastName, Email, Phone),
          _Mode(Mode), _AccountNumber(AccountNumber),
          _PinCode(PinCode), _AccountBalance(AccountBalance) {}
    clsBankClient() : clsPerson("", "", "", ""), _Mode(enMode::EmptyMode),
                      _AccountNumber(""), _PinCode(""), _AccountBalance(0) {}

    static vector<clsBankClient> FillVectorFromFile()
    {
        vector<string> vLineRecord;
        vector<clsBankClient> vAccountsLine;
        string lineRecord;
        fstream myFile;
        myFile.open(fileName, ios::in);
        if (myFile.is_open())
        {
            while (getline(myFile, lineRecord))
            {
                if (lineRecord.empty())
                    continue;
                vLineRecord.clear();
                _SplitLineToVector(vLineRecord, lineRecord, separator);
                vAccountsLine.push_back(_ConvertLineVectorToClassObject(vLineRecord));
            }
            myFile.close();
        }
        return vAccountsLine;
    }
    bool IsEmpty() const
    {
        return _Mode == enMode::EmptyMode;
    }
    string AccountNumber() const
    {
        return _AccountNumber;
    }
    void SetPinCode(const string &PinCode)
    {
        _PinCode = PinCode;
    }
    string PinCode() const
    {
        return _PinCode;
    }
    void SetAccountBalance(const float AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }
    float AccountBalance() const
    {
        return _AccountBalance;
    }
    void Print() const
    {
        cout << "\n--------------- Client Card ---------------"
             << "\nFirst Name : " << FirstName()
             << "\nLast Name  : " << LastName()
             << "\nFull Name  : " << FullName()
             << "\nPhone      : " << Phone()
             << "\nEmail      : " << Email()
             << "\nAcc.Num    : " << AccountNumber()
             << "\nPIN Code   : " << PinCode()
             << "\nBalance    : " << AccountBalance()
             << "\n-------------------------------------------\n";
    }
    static clsBankClient GetAddNewClientObject(const string &AccountNumber)
    {
        return clsBankClient(enMode::AddNewMode, "", "", "", "",
                             AccountNumber, "", 0);
    }
    static clsBankClient Find(const string &AccountNumber)
    {
        clsBankClient clint1 =
            _SearchInVector(FillVectorFromFile(), AccountNumber);
        return clint1;
    }
    static clsBankClient Find(const string &AccountNumber,
                              const string &PinCode)
    {
        clsBankClient clint1 = Find(AccountNumber);
        if (!clint1.IsEmpty() && clint1.PinCode() == PinCode)
            return clint1;
        else
            return clsBankClient();
    }

    static bool IsClientExist(const string &AccountNumber)
    {
        return !Find(AccountNumber).IsEmpty();
    }
    enum enSaveResults
    {
        svFailEmptyObject,
        svSucceeded,
        svFaildAccNumIsExistAlready,
        svFailOpenFile
    };
    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::UpdateMode:
        {
            vector<clsBankClient> vAccountsLine = FillVectorFromFile();
            for (clsBankClient &client : vAccountsLine)
            {
                if (client.AccountNumber() == AccountNumber())
                {
                    client = *this;
                    break;
                }
            }
            if (_ReFillFileFromNewVector(vAccountsLine))
                return clsBankClient::enSaveResults::svSucceeded;
            break;
        }
        case enMode::AddNewMode:
        {
            if (IsClientExist(_AccountNumber))
            {
                return clsBankClient::enSaveResults::svFaildAccNumIsExistAlready;
            }
            else
            {
                if (_AddNew(*this))
                {
                    _Mode = enMode::UpdateMode;
                    return clsBankClient::enSaveResults::svSucceeded;
                }
                break;
            }
        }
        default:
            return clsBankClient::enSaveResults::svFailEmptyObject;
        }
        return clsBankClient::enSaveResults::svFailOpenFile;
    }

    ~clsBankClient() = default;
};