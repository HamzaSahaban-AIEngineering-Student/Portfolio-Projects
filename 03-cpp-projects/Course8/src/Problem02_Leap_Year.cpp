//
// Created by User on 14/12/26.
//
#include <iostream>
using namespace std;

bool isLeapYear(short year) {
    if (year % 400 == 0)
        return true;
    if (year % 100 == 0)
        return false;
    if (year % 4 == 0)
        return true;
    return false;
}

short ReadYear() {
    short year;
    cout << "Enter the year that you want to check? ";
    cin >> year;
    return year;
}

int main() {
    short year = ReadYear();
    if (isLeapYear(year)) {
        cout << "yes, Year [" << year << "] is Leap Year:)\n\n";
    }else {
        cout <<"No, Year [" << year << "] is NOT Leap Year :(\n\n";
    }
}