//
// Created by User on 15/12/26.
//
#include <iostream>
using namespace std;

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

short NumberOfDaysFromTheBeginingOfTheYear(short days, short month, short year) {
    short totalDays = 0;
    for (int i = 1; i < month; i++) {
        totalDays += NumberOfDaysInAMonth(i, year);
    }
    totalDays += days;
    return totalDays;
}

struct stDate {
    short Year;
    short Month;
    short Day;
};

stDate GetDateFromDayOrderInYear(short DateOrderInYear, short year) {
    stDate date;
    short remainingDays = DateOrderInYear;
    short MonthDays = 0;

    date.Year = year;
    date.Month = 1;

    while (true) {
        MonthDays = NumberOfDaysInAMonth(date.Month, year);
        if (remainingDays > MonthDays) {
            remainingDays -= MonthDays;
            date.Month++;
        }else {
            date.Day = remainingDays;
            break;
        }

    }
    return date;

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

int main() {
    short year = ReadYear();
    short month = ReadMonth();
    short days = ReadDay();
    short DaysOrderInAYear = NumberOfDaysFromTheBeginingOfTheYear(days, month, year);

    cout << "\nNumber of Days from the begining of the year is " <<
        NumberOfDaysFromTheBeginingOfTheYear(days, month, year) << "\n\n";

    stDate date;
    date = GetDateFromDayOrderInYear(DaysOrderInAYear, year);
    cout << "Date for [" << DaysOrderInAYear << "] is: ";
    cout << date.Day << "/" << date.Month << "/" << date.Year;
    return 0;
}
