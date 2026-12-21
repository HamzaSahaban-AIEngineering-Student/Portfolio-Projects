//
// Created by User on 14/12/26.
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

int NumberOfHoursInAMonth(short month, short year) {
    return NumberOfDaysInAMonth(month, year) * 24;
}

int NumberOfMinutesInAMonth(short month, short year) {
    return NumberOfHoursInAMonth(month, year) * 60;
}

int NumberOfSecondsInAMonth(short month, short year) {
    return NumberOfMinutesInAMonth(month, year) * 60;
}

short ReadYear() {
    short year;
    cout << "Enter the year that you want to check? ";
    cin >> year;
    return year;
}

short ReadMonth() {
    short mon;
    cout << "Enter the year that you want to check? ";
    cin >> mon;
    return mon;
}

int main() {
    short Year = ReadYear();
    short Month = ReadMonth();

    cout << "\nNumber of Days in Month [" << Month << "] is "
<< NumberOfDaysInAMonth(Month, Year);
    cout << "\nNumber of Hours in Month [" << Month << "] is "
    << NumberOfHoursInAMonth(Month, Year);
    cout << "\nNumber of Minutes in Month [" << Month << "] is "
    << NumberOfMinutesInAMonth(Month, Year);
    cout << "\nNumber of Seconds in Month [" << Month << "] is "
    << NumberOfSecondsInAMonth(Month, Year);
    return 0;
}