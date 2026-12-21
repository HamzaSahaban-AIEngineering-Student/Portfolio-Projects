//
// Created by User on 14/12/26.
//
#include <iostream>
using namespace std;

bool isLeapYear(short year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0; 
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