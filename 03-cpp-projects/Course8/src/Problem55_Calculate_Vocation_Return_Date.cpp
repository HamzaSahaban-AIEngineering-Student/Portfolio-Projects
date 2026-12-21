//
// Created by User on 18/12/26.
//
#include <iostream>
using namespace std;

struct stDate {
    short Year;
    short Month;
    short Day;
};

string DayShortName(short DayOfWeekOrder) {
    string arrDayNames[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    return arrDayNames[DayOfWeekOrder];
}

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

short DayOfWeekOrder(stDate Date) {
    return DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
}

bool isLastDayInAMonth(stDate Date) {
    return (Date.Day == NumberOfDaysInAMonth(Date.Month, Date.Year));
}

bool isLastMonthInAYear(short month) {
    return month == 12;
}

bool isDate1LessThanDate2(stDate Date1, stDate Date2) {
    return (Date1.Year < Date2.Year) ? true : (Date1.Year == Date2.Year) ?
        (Date1.Month < Date2.Month ? true : (Date1.Month == Date2.Month ?
            Date1.Day < Date2.Day : false)): false;
}

bool isWeekEnd(stDate Date) {
    short idx = DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
    return (idx == 6 || idx == 0);
}

bool isBusinessDay(stDate Date) {
    return !isWeekEnd(Date);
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



stDate CalculateVacationReturnDate(stDate From, int numberOfDays) {
    short WeekEndCounter = 0;
    while (isWeekEnd(From)) {
        From = IncreaseDateByOneDay(From);
    }

    for (short i = 0; i <= numberOfDays + WeekEndCounter; i++) {
        if (isWeekEnd(From))
            WeekEndCounter++;
        From = IncreaseDateByOneDay(From);
    }
    return From;
}

short ReadVacationDays()
{
    short Days;
    cout << "\nPlease enter vacation days? ";
    cin >> Days;
    return Days;
}

int main() {
    cout << "Vocation Starts: ";
    stDate From = ReadFullDate();

    cout << "\nVocation from: " << DayShortName(DayOfWeekOrder(From)) << " , " << From.Day << "/" << From.Month << "/" << From.Year << endl;
    short VacationDays = ReadVacationDays();

    stDate ReturnDate = CalculateVacationReturnDate(From, VacationDays);

    cout << "\n\nReturn Date: " << DayShortName(DayOfWeekOrder(ReturnDate)) << " , " << ReturnDate.Day <<
        "/" << ReturnDate.Month << "/" << ReturnDate.Year << endl;
    return 0;
}