//
// Created by User on 16/12/26.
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

int main() {
    stDate Date1 = ReadFullDate();

    Date1 = IncreaseDateByOneDay(Date1);

    cout << "\nDate after adding one day is :" << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
    return 0;
}
