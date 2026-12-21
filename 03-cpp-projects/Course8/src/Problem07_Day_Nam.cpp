//
// Created by User on 15/12/26.
//
/*
 * Write a program that reads a date (day, month, and year)
 * and prints the corresponding day of the week.
 *
 * Use the following Gregorian calendar formula with integer division:
 *
 * a = (14 - month) / 12
 * y = year - a
 * m = month + 12 * a - 2
 * d = (day + y + y / 4 - y / 100 + y / 400 + (31 * m) / 12) % 7
 *
 * Day index:
 * 0 = Sunday, 1 = Monday, 2 = Tuesday, 3 = Wednesday,
 * 4 = Thursday, 5 = Friday, 6 = Saturday
 *
 * Example:
 * Input:  day = 2, month = 8, year = 1953
 * Output: Sunday
 */

#include <iostream>
using namespace std;

short DayOfWeekOrder(short day, short month, short year) {
    short a, y, m;
    a = (14 - month) / 12;
    y = year - a;
    m = month + (12 * a) - 2;
    // gregorian:
    // 0:sunn, 1:mon, 2:Tue...etc
    return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

string DayShortName(short DayOfWeekOrder) {
    string arrDayNames[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    return arrDayNames[DayOfWeekOrder];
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
    short day = ReadDay();
    short month = ReadMonth();
    short Year = ReadYear();

    cout << "\nDate      :" << day << "/" << month << "/" << Year;
    cout << "\nDay Order :" << DayOfWeekOrder(day, month, Year);
    cout << "\nDay Name  :" << DayShortName(DayOfWeekOrder(day, month, Year));
    return 0;


}
