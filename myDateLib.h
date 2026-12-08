#pragma once
#include <iostream>
#include <string>
#include <ctime>
#include <limits>
class clsDate
{
public:
    struct stDate
    {
        short Year;
        short Month;
        short Day;
    };

private:
    stDate _MyDate;
    void setValidDate()
    {
        if (!isValidDate(_MyDate))
        {
            std::cout << "InValid Date, Enter Again\n";
            _MyDate = getValidDate();
        }
    }
    static short readNumber(const short from, const short to)
    {
        short Number = 0;
        std::cin >> Number;
        while (std::cin.fail() || std::cin.peek() != '\n' || Number < from || to < Number)
        {
            if (std::cin.fail() || std::cin.peek() != '\n')
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else
            {
                std::cout << "\nEnter A Positive Numeric Value["
                          << from << ", " << to << "]:\n";
            }
            std::cout << "Enter Number: ";
            std::cin >> Number;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return Number;
    }

public:
    static bool isValidDate(const stDate userDate)
    {
        return !(userDate.Year < 1 || userDate.Month < 1 || userDate.Day < 1 ||
                 userDate.Month > 12 ||
                 userDate.Day > countDaysInMonth(userDate.Month, userDate.Year));
    }
    bool isValidDate() const
    {
        return isValidDate(_MyDate);
    }

    static stDate getValidDate()
    {
        stDate userDate;
        std::cout << "Enter Date:\n"
                  << "Enter Year To Check  : ";
        userDate.Year = readNumber(1, 32000);
        std::cout << "Enter Month To Check : ";
        userDate.Month = readNumber(1, 12);
        std::cout << "Enter Day To Check   : ";
        userDate.Day = readNumber(1, countDaysInMonth(userDate.Month, userDate.Year));
        return userDate;
    }

    clsDate(const short day, const short month, const short year)
    {
        _MyDate.Day = day;
        _MyDate.Month = month;
        _MyDate.Year = year;
        setValidDate();
    }
    clsDate(const stDate date)
    {
        _MyDate = date;
        setValidDate();
    }
    static stDate getCurrentDate()
    {
        stDate currentDate;
        // 1. الحصول على الوقت الحالي بالثواني من النظام
        time_t now = time(0);
        // 2. تحويل الثواني إلى هيكل (Struct tm) عشان نقدر نقراه
        tm *ltm = localtime(&now);
        // 3. استخراج السنة، الشهر، واليوم وحفظهم في متغيرات
        // بنجمع 1900 لأن الخاصية tm_year بتبدأ العد من سنة 1900
        currentDate.Year = 1900 + ltm->tm_year;
        // بنجمع 1 لأن الخاصية tm_mon بتبدأ العد من 0 (يعني شهر يناير رقمه 0)
        currentDate.Month = 1 + ltm->tm_mon;
        // اليوم مش بيحتاج تعديل
        currentDate.Day = ltm->tm_mday;
        return currentDate;
    }
    clsDate()
    {
        _MyDate = getCurrentDate();
    }
    void setDate(const short day, const short month, const short year)
    {
        _MyDate.Day = day;
        _MyDate.Month = month;
        _MyDate.Year = year;
        setValidDate();
    }
    stDate getDate() const
    {
        return _MyDate;
    }
    static bool isLeapYear(const long year)
    {
        return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
    }
    bool isLeapYear() const
    {
        return isLeapYear(_MyDate.Year);
    }
    static short daysInYear(const short year)
    {
        return isLeapYear(year) ? 366 : 365;
    }
    short daysInYear() const
    {
        return daysInYear(_MyDate.Year);
    }
    static short countDaysInMonth(const short month, const short year)
    {
        if (month == 2 || month == 4 || month == 6 || month == 9 || month == 11)
            return month == 2 ? (isLeapYear(year) ? 29 : 28) : 30;
        return 31;
    }
    short countDaysInMonth() const
    {
        return countDaysInMonth(_MyDate.Month, _MyDate.Year);
    }
    static short dayOrderInWeek(const short dayNum, const short month, const short year)
    {
        // Sakamoto's Algorithm - Calculates Day
        short a = (14 - month) / 12;
        short y = year - a;
        short m = month + (12 * a) - 2;
        return (dayNum + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
    }
    short dayOrderInWeek() const
    {
        return dayOrderInWeek(_MyDate.Day, _MyDate.Month, _MyDate.Year);
    }
    static void printMonthCalendar(const short month, const short year)
    {
        short day = 1;
        short currentDayOrder = dayOrderInWeek(1, month, year);
        short daysInMonth = countDaysInMonth(month, year);
        for (short i = 1; i < daysInMonth + 7; i++)
        {
            if (day <= daysInMonth && currentDayOrder + 1 == i)
            {
                std::cout << day << '\t';
                if (i % 7 == 0 && day < daysInMonth)
                    std::cout << "\n\n";
                currentDayOrder++;
                day++;
            }
            else
                std::cout << '\t';
        }
    }
    void printMonthCalendar() const
    {
        return printMonthCalendar(_MyDate.Month, _MyDate.Year);
    }
    static void printYearCalender(const short year)
    {
        static const std::string monthsArray[12] = {"Jan", "Feb", "Mar", "Apr",
                                                    "May", "Jun", "Jul", "Aug",
                                                    "Sep", "Oct", "Nov", "Dec"};
        std::cout << "\n\n                Calender : " << year << '\n';
        for (short i = 1; i <= 12; i++)
        {
            std::cout << "\n======================= " << monthsArray[i - 1] << " =======================\n"
                      << "Sun" << "\tMon" << "\tTue" << "\tWed" << "\tThu" << "\tFri" << "\tSat\n";
            printMonthCalendar(i, year);
            std::cout << "\n===================================================\n";
        }
    }
    void printYearCalender() const
    {
        return printYearCalender(_MyDate.Year);
    }
    static void printDate(const short day, const short month, const short year)
    {
        std::cout << day << "/" << month << "/" << year << '\n'
                  << year << "(y)/ " << month << "(m)/ " << day << "(d)\n";
    }
    void printDate() const
    {
        return printDate(_MyDate.Day, _MyDate.Month, _MyDate.Year);
    }
    static short dayOrderInYear(const short dayNum, const short month, const short year)
    {
        short totalDays = 0;
        for (short i = 1; i < month; i++)
        {
            totalDays += countDaysInMonth(i, year);
        }
        return totalDays + dayNum;
    }
    short dayOrderInYear() const
    {
        return dayOrderInYear(_MyDate.Day, _MyDate.Month, _MyDate.Year);
    }
    static stDate countMonthsAndDaysFromDaysNumAndYear(int daysNum, short year)
    {
        stDate creatDate;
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
                daysInMonth = countDaysInMonth(i, year);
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
    static stDate addDaysToDate(stDate newDate, int daysToAdd)
    {
        if (daysToAdd <= 0)
            return newDate;
        while (daysToAdd > 0)
        {
            short daysInMonth = countDaysInMonth(newDate.Month, newDate.Year);
            short remainDaysInYear = 0;
            for (short i = newDate.Month; i <= 12; i++)
            {
                remainDaysInYear += countDaysInMonth(i, newDate.Year);
            }
            remainDaysInYear -= newDate.Day;
            if (daysToAdd <= (daysInMonth - newDate.Day))
            {
                newDate.Day += daysToAdd;
                break;
            }
            else if (daysToAdd <= remainDaysInYear)
            {
                daysToAdd -= (daysInMonth - newDate.Day);
                newDate.Month++;
                newDate.Day = 0;
            }
            else
            {
                daysToAdd -= remainDaysInYear;
                newDate.Year++;
                newDate.Month = 1;
                newDate.Day = 0;
            }
        }
        return newDate;
    }
    stDate addDaysToDate(int daysToAdd)
    {
        _MyDate = addDaysToDate(_MyDate, daysToAdd);
        return _MyDate;
    }
    static bool isLastDayInMonth(const short day, const short month, const short year)
    {
        return day == countDaysInMonth(month, year);
    }
    bool isLastDayInMonth() const
    {
        return isLastDayInMonth(_MyDate.Day, _MyDate.Month, _MyDate.Year);
    }
    static stDate addOneDayToDate(short day, short month, short year)
    {
        short daysInMonth = countDaysInMonth(month, year);
        if (day < daysInMonth)
            day++;
        else
        {
            if (month < 12)
            {
                month++;
                day = 1;
            }
            else
            {
                year++;
                month = 1;
                day = 1;
            }
        }
        stDate newDate;
        newDate.Day = day;
        newDate.Month = month;
        newDate.Year = year;
        return newDate;
    }
    stDate addOneDayToDate()
    {
        _MyDate = addOneDayToDate(_MyDate.Day, _MyDate.Month, _MyDate.Year);
        return _MyDate;
    }
    static stDate getBiggeststDate(const stDate date1, const stDate date2)
    {
        return (date1.Year > date2.Year
                    ? date1
                    : (date1.Year < date2.Year
                           ? date2
                           : (date1.Month > date2.Month
                                  ? date1
                                  : (date1.Month < date2.Month
                                         ? date2
                                         : (date1.Day > date2.Day ? date1 : date2)))));
    }
    static stDate getSmalleststDate(const stDate date1, const stDate date2)
    {
        return (date1.Year < date2.Year
                    ? date1
                    : (date1.Year > date2.Year
                           ? date2
                           : (date1.Month < date2.Month
                                  ? date1
                                  : (date1.Month > date2.Month
                                         ? date2
                                         : (date1.Day < date2.Day ? date1 : date2)))));
    }
    static int countDaysInDate(const short startYear, const stDate date)
    {
        int daysYear = 0;
        for (short i = startYear; i < date.Year; i++)
        {
            daysYear += daysInYear(i);
        }
        return daysYear + dayOrderInYear(date.Day, date.Month, date.Year);
    }
    static int differenceBetweenTwoDates(const stDate date1, const stDate date2)
    {
        stDate biggestDate = getBiggeststDate(date1, date2),
               smallestDate = getSmalleststDate(date1, date2);
        return countDaysInDate(smallestDate.Year, biggestDate) -
               countDaysInDate(smallestDate.Year, smallestDate);
    }
    int differenceBetweenCurrentDateAndDate2(const stDate date2) const
    {
        return differenceBetweenTwoDates(_MyDate, date2);
    }
};