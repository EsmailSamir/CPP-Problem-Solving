#include <iostream>
#include <limits>
using namespace std;
struct Date
{
    short Year;
    short Month;
    short Day;
};
short readNumber(const short from, const short to)
{
    short Number = 0;
    cin >> Number;
    while (cin.fail() || cin.peek() != '\n' || Number < from || to < Number)
    {
        if (cin.fail() || cin.peek() != '\n')
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else
        {
            cout << "\nEnter A Positive Numeric Value["
                 << from << ", " << to << "]:\n";
        }
        cout << "Enter Number: ";
        cin >> Number;
    }
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return Number;
}
bool isLeapYear(const short year)
{
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}
short countDaysInMonth(const short month, const bool leapYear)
{
    if (month == 2 || month == 4 || month == 6 || month == 9 || month == 11)
        return month == 2 ? (leapYear ? 29 : 28) : 30;
    return 31;
}
short daysInYear(const short year)
{
    return isLeapYear(year) ? 366 : 365;
}
short DayOrderInYear(const bool leapYear, const short dayNum, const short month)
{
    short totalDays = 0;
    for (short i = 1; i < month; i++)
    {
        totalDays += countDaysInMonth(i, leapYear);
    }
    return totalDays + dayNum;
}
Date countMonthsAndDaysFromDaysNumAndYear(int daysNum, short year)
{
    Date creatDate;
    if (daysNum <= 0)
    {
        creatDate.Year = year;
        creatDate.Month = 1;
        creatDate.Day = 1;
        return creatDate;
    }
    short daysInMonth = 0, i = 1;
    while (daysNum > 0)
    {
        short dayNumInYear = daysInYear(year);
        if (daysNum > dayNumInYear)
        {
            year++;
            daysNum -= dayNumInYear;
        }
        else
        {
            daysInMonth = countDaysInMonth(i, isLeapYear(year));
            if (daysInMonth < daysNum)
            {
                daysNum -= daysInMonth;
                i++;
            }
            else
                break;
        }
    }
    creatDate.Month = i;
    creatDate.Day = daysNum;
    creatDate.Year = year;
    return creatDate;
}
int main()
{
    cout << "Enter Year To Check  : ";
    short year = readNumber(1, 32600);
    bool leapYear = isLeapYear(year);
    cout << "\nEnter Month To Check : ";
    short month = readNumber(1, 12);
    short daysInMonth = countDaysInMonth(month, leapYear);
    cout << "\nEnter Day To Check   : ";
    short dayNum = readNumber(1, daysInMonth);
    short dayOrder = DayOrderInYear(leapYear, dayNum, month);
    Date creatDate = countMonthsAndDaysFromDaysNumAndYear(dayOrder, year);
    cout << "\nNumber Of Days From Begining Of Year = " << dayOrder
         << "\n\nDate For [" << dayOrder << "] IN " << year << " Is : "
         << creatDate.Year << "(y)/ " << creatDate.Month << "(m)/ " << creatDate.Day << "(d)\n";
    return 0;
}