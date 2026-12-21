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

bool isValidDate(stDate Date) {
    if (Date.Day < 1 || Date.Day > 31)
        return false;

    if (Date.Month < 1 || Date.Month > 12)
        return false;

    if (Date.Month == 2) {
        if (isLeapYear(Date.Year)) {
            if (Date.Day > 29)
                return false;

            if (Date.Day > 28)
                return false;
        }
    }

    int DaysInMonth = NumberOfDaysInAMonth(Date.Month, Date.Year);
    if (Date.Day > DaysInMonth)
        return false;

    return true;
}

int main() {
    cout << "Enter date:\n";
    stDate Date = ReadFullDate();

    if (isValidDate(Date))
        cout << "Yes, it is a valid date:D";
    else
        cout << "No, it is not a valid date D:";

    return 0;
}
