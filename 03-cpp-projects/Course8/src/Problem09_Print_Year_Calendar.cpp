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

short DayOfWeekOrder(short day, short month, short year) {
    short a, y, m;
    a = (14 - month) / 12;
    y = year - a;
    m = month + (12 * a) - 2;
    // gregorian:
    // 0:sunn, 1:mon, 2:Tue...etc
    return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
}

string MonthShortName(int MonthNumber) {
    string arrMonthNames[12] = {
        "Jan", "Feb", "Mar", "Apr", "May",
        "Jun", "Jul", "Agu", "Sep", "Oct",
        "Nov", "Dec"
    };

    return arrMonthNames[MonthNumber - 1];
}

void PrintMonthCalendar(short Month, short Year) {
    int NumberOfDays;
    int Current = DayOfWeekOrder(1, Month, Year);
    NumberOfDays = NumberOfDaysInAMonth(Month, Year);

    // print the current month name;
    printf("\n _______________%s________________\n\n", MonthShortName(Month).c_str());

    // print the cols
    printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

    int i;
    for (i = 0; i < Current; i++) {
        printf("     ");
    }
    for (int j = 1; j <= NumberOfDays; j++) {
        printf("%5d", j);
        if (++i == 7) {
            i = 0;
            printf("\n");
        }
    }

    printf("\n __________________________________\n");
}

void PrintYearCalendar(short Year) {
    printf("\n ________________________________\n\n");
    printf("            Calendar - %d    ", Year);
    printf("\n ________________________________\n\n");
    for (int i = 1; i <= 12; i++) {
        PrintMonthCalendar(i, Year);
    }
}

short ReadYear() {
    short year;
    cout << "Enter the year that you want to check? ";
    cin >> year;
    return year;
}

int main() {
    short year = ReadYear();
    PrintYearCalendar(year);
    return 0;
}
