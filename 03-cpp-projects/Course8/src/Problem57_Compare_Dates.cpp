//
// Created by User on 15/12/26.
//
#include <iostream>
using namespace std;

enum enDatesCompare{
    Before = -1, Equal = 0, After = 1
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
    date.Year = ReadYear();
    date.Month = ReadMonth();
    date.Day = ReadDay();

    return date;
}

bool isDate1LessThanDate2(stDate Date1, stDate Date2) {
    return (Date1.Year < Date2.Year) ? true : (Date1.Year == Date2.Year) ?
        (Date1.Month < Date2.Month ? true : (Date1.Month == Date2.Month ?
            Date1.Day < Date2.Day : false)): false;
}

bool isDate1EqualsThanDate2(stDate Date1, stDate Date2) {
    return (Date1.Year == Date2.Year ? (Date1.Month == Date2.Month ? (Date1.Day == Date2.Day ? true : false) : false ): false);
}

bool isDate1AfterDate2(stDate Date1, stDate Date2) {

    return (!isDate1LessThanDate2(Date1, Date2)) && !isDate1EqualsThanDate2(Date1, Date2);

}

enDatesCompare enCompareDates(stDate Date1, stDate Date2) {
    if (isDate1LessThanDate2(Date1, Date2))
        return enDatesCompare::Before;

    if (isDate1EqualsThanDate2(Date1, Date2))
        return enDatesCompare::Equal;

    // if (isDate1AfterDate2(Date1, Date2))
    //     return enDatesCompare::After;

    // This is faster
    return enDatesCompare::After;

}

int main() {
    stDate Date1 = ReadFullDate();
    cout << endl;
    stDate Date2 = ReadFullDate();

    if (isDate1LessThanDate2(Date1, Date2))
        cout << "\nYes, Date1 is After than Date2.";
    else
        cout << "\nNo, Date1 is NOT After than Date2.";

    return 0;
}
