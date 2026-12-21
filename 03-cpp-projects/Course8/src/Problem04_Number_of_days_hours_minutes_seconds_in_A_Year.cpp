//
// Created by User on 14/12/26.
//

#include <iostream>
using namespace std;

bool isLeapYear(short year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

short NumberOfDaysInAYear(short year) {
    return isLeapYear(year) ? 366 : 365;
}

int NumberOfHoursInAYear(short year) {
        return NumberOfDaysInAYear(year) * 24;
}

int NumberOfMinutesInAYear(short year) {
    return NumberOfHoursInAYear(year) * 60;
}

int NumberOfSecondsInAYear(short Year) {
    return NumberOfMinutesInAYear(Year) * 60;
}

short ReadYear() {
    short year;
    cout << "Enter the year that you want to check? ";
    cin >> year;
    return year;
}

int main() {
    short Year = ReadYear();
    cout << "\nNumber of Days in Year [" << Year << "] is "
    << NumberOfDaysInAYear(Year);
    cout << "\nNumber of Hours in Year [" << Year << "] is "
    << NumberOfHoursInAYear(Year);
    cout << "\nNumber of Minutes in Year [" << Year << "] is "
    << NumberOfMinutesInAYear(Year);
    cout << "\nNumber of Seconds in Year [" << Year << "] is "
    << NumberOfSecondsInAYear(Year);
    return 0;
}