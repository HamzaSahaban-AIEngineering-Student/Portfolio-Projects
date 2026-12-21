//
// Created by User on 15/12/26.
//
#include <iostream>
using namespace std;

struct stDate {
    short Year;
    short Month;
    short Day;
};

bool isLeapYear(short year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

short NumberOfDaysInAMonth(short month, short year) {
    if (month < 1 || month > 12)
        return 0;

    if (month == 2)
        return isLeapYear(year) ? 29 : 28;

    short arr31Days[7] = {1, 3, 5, 7, 8, 10, 12};
    for (int i = 0; i < 7; i++) {
        if (month == arr31Days[i])
            return 31;
    }
    return 30;
}

bool isLastDayInAMonth(stDate Date) {
    return (Date.Day == NumberOfDaysInAMonth(Date.Month, Date.Year));
}

bool isLastMonthInAYear(short month) {
    return month == 12;
}

short NumberOfDaysFromTheBeginingOfTheYear(short days, short month, short year) {
    short totalDays = 0;
    for (int i = 1; i < month; i++) {
        totalDays += NumberOfDaysInAMonth(i, year);
    }
    totalDays += days;
    return totalDays;
}

short ReadYear() {
    short year;
    cout << "Enter the year that you want to check? ";
    cin >> year;
    return year;
}

short ReadMonth() {
    short mon;
    cout << "Enter the month that you want to check? ";
    cin >> mon;
    return mon;
}

short ReadDay() {
    short day;
    cout << "Enter the day of the month that you want to check? ";
    cin >> day;
    return day;
}

stDate ReadFullDate() {
    stDate date;
    date.Day = ReadDay();
    date.Month = ReadMonth();
    date.Year = ReadYear();

    return date;
}

bool isDate1LessThanDate2(stDate Date1, stDate Date2) {
    return (Date1.Year < Date2.Year) ? true : (Date1.Year == Date2.Year) ?
        (Date1.Month < Date2.Month ? true : (Date1.Month == Date2.Month ?
            Date1.Day < Date2.Day : false)): false;
}

stDate IncreaseDateByOneDay(stDate date) {
    if (isLastDayInAMonth(date) && isLastMonthInAYear(date.Month)) {
        date.Day = 1;
        date.Month = 1;
        date.Year += 1;
    }else if (isLastDayInAMonth(date)) {
        date.Day = 1;
        date.Month += 1;
    }else {
        date.Day += 1;
    }
    return date;
}

void SwapDate(stDate& Date1, stDate& Date2) {
    stDate temp;
    temp.Year = Date1.Year;
    temp.Month = Date1.Month;
    temp.Day = Date1.Day;

    Date1.Year = Date2.Year;
    Date1.Month = Date2.Month;
    Date1.Day = Date2.Day;

    Date2.Year = temp.Year;
    Date2.Month = temp.Month;
    Date2.Day = temp.Day;
}

int GetDifferenceInDays(stDate Date1, stDate Date2, bool IncludeEndDay = false) {
    int days = 0;
    short SwapFlagValue = 1;
    if (!isDate1LessThanDate2(Date1, Date2)) {
        SwapDate(Date1, Date2);
        SwapFlagValue = -1;
    }

    while (isDate1LessThanDate2(Date1, Date2)) {
        days++;
        Date1 = IncreaseDateByOneDay(Date1);
    }
    return IncludeEndDay ? ++days * SwapFlagValue : days * SwapFlagValue;
}

int main() {
    stDate Date1 = ReadFullDate();
    cout << endl;
    stDate Date2 = ReadFullDate();

    cout << "\nDifference is: " << GetDifferenceInDays(Date1, Date2) << " Day(s).";
    cout << "\nDifference (Including End Day) is: " << GetDifferenceInDays(Date1, Date2, true) << " Day(s).";

    return 0;
}

