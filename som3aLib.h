#pragma once
#include <iostream>
#include <limits>
using namespace std;

short readNumber(const short from, const short to)
{
    short number;
    cout << "Enter Number: ";
    cin >> number;
    while (cin.fail() || cin.peek() != '\n' || number < from || to < number)
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), L'\n');
        cout << "\nEnter A Positive Numeric Value["
             << from << ", " << to << "]:\n"
             << "Enter Number: ";
        cin >> number;
    }
    return number;
}

short limitsOfRandom(const short from, const short to)
{
    return rand() % (to - from + 1) + from;
}

void createRandomArray(short array[], const short length)
{
    for (short i = 0; i < length; i++)
    {
        array[i] = limitsOfRandom(0, 100);
    }
}

void printArray(const short array[], const short length)
{
    cout << "{";
    for (short i = 0; i < length; i++)
    {
        if (i < length - 1)
        {
            cout << array[i] << ", ";
            if ((i + 1) % 10 == 0)
                cout << '\n';
        }
        else
            cout << array[i] << "}\n";
    }
}

bool testPrimeNumber(const int number)
{
    if (number < 2)
        return false;
    for (int i = 2; i <= number / 2; i++)
    {
        if (number % i == 0)
            return false;
    }
    return true;
}

bool getMore()
{
    char more = ' ';
    cout << "do you want to add more clients\n"
         << "(n)No, (y)Yes : ";
    cin >> more;
    while (cin.fail() || (tolower(more) != 'y' && tolower(more) != 'n'))
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cout << "do you want to add more clients\n"
             << "(n)No, (y)Yes : ";
        cin >> more;
    }
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (tolower(more) == 'y')
        return true;
    return false;
}

string readString()
{
    string name;
    cout << "Enter Name: ";
    getline(cin >> ws, name);
    return name;
}

float myAbsFunction(float number)
{
    if (number < 0)
        number *= -1;
    return number;
}

short validation(short number, const short from, const short to)
{
    while (cin.fail() || cin.peek() != '\n' || number < from || to < number)
    {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), L'\n');
        cout << "\nEnter A Numeric Value["
             << from << ", " << to << "]:\n"
             << "Enter Number: ";
        cin >> number;
    }
    return number;
}

void readArray(short array[], const short length, const short from, const short to)
{
    cout << "\nEnter Array Elements:\n";
    for (short i = 0; i < length; i++)
    {
        cout << "Element [" << i + 1 << "]: ";
        readNumber(from, to);
    }
}

bool checkIdentityMatrix3_3(const short matrix[][3],
                            const short rows, const short columns)
{
    for (short i = 0; i < rows; i++)
    {
        for (short j = 0; j < columns; j++)
        {
            if (i == j && matrix[i][j] != 1)
                return false;
            else if (i != j && matrix[i][j] != 0)
                return false;
        }
    }
    return true;
}

short countNumInMatrix(const short matrix[][3], const short rows,
                       const short columns, const short num)
{
    short count = 0;
    for (short i = 0; i < rows; i++)
    {
        for (short j = 0; j < columns; j++)
        {
            if (matrix[i][j] == num)
                count++;
        }
    }
    return count;
}

bool isVowel(const wchar_t letter)
{
    const wstring arrayVowel = L"aeoiu";
    return arrayVowel.find(towlower(letter)) != wstring::npos;
}

size_t countVowelLetters(const wstring &text)
{
    size_t vowel = 0;
    for (size_t i = 0; i < text.length(); i++)
    {
        if (isVowel(text[i]))
            vowel++;
    }
    return vowel;
}