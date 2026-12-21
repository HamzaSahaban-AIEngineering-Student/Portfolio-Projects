//
// Created by User on 17/12/26.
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

bool isDate1LessThanDate2(stDate Date1, stDate Date2) {
    return (Date1.Year < Date2.Year) ? true : (Date1.Year == Date2.Year) ?
        (Date1.Month < Date2.Month ? true : (Date1.Month == Date2.Month ?
            Date1.Day < Date2.Day : false)): false;
}

int GetDifferenceInDays(stDate Date1, stDate Date2, bool IncludeEndDay = false) {
    int days = 0;
    while (isDate1LessThanDate2(Date1, Date2)) {
        days++;
        Date1 = IncreaseDateByOneDay(Date1);
    }
    return IncludeEndDay ? ++days : days;
}

bool isEndOfWeek(stDate Date) {
    return DayOfWeekOrder(Date) == 6;
}

bool isWeekEnd(stDate Date) {
    short idx = DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
    return (idx == 6 || idx == 0);
}

bool isBusinessDay(stDate Date) {
    return !isWeekEnd(Date);
}

short DaysUntilEndOfWeek(stDate Date) {
    // if (isEndOfWeek(Date)) {
    //     return 0;
    // }
    // short i;
    // for ( i = 1; i <= 6; i++) {
    //     if (isEndOfWeek(Date)) {
    //         break;
    //     }else {
    //         IncreaseDateByOneDay(Date);
    //     }
    // }
    // return i;

    return 6 - DayOfWeekOrder(Date);
}

short DaysUntilEndOfMonth(stDate Date) {
    stDate EndOfMonthDate;
    EndOfMonthDate.Day = NumberOfDaysInAMonth(Date.Month, Date.Year);
    EndOfMonthDate.Month = Date.Month;
    EndOfMonthDate.Year = Date.Year;

    return GetDifferenceInDays(Date, EndOfMonthDate, true);
}

short DaysUntilEndOfYear(stDate Date) {
    stDate EndOfYearDate;
    EndOfYearDate.Day = 31;
    EndOfYearDate.Month = 12;
    EndOfYearDate.Year = Date.Year;
    return GetDifferenceInDays(Date, EndOfYearDate, true);
}

stDate GetSystemDate() {
    stDate Date;
    time_t t = time(0);
    tm* now = localtime(&t);

    Date.Year = now->tm_year;
    Date.Month = now->tm_mon;
    Date.Day = now->tm_mday;
    return Date;
}

int main() {
    stDate Date1 = GetSystemDate();
    cout << "\nToday is " << DayShortName(DayOfWeekOrder(Date1)) << " , "
        << Date1.Day << "/" << Date1.Month << "/" << Date1.Year << endl;
    // -----------------

    cout << "\nIs it End of Week?\n";
    if (isEndOfWeek(Date1))
        cout << "Yes, it's Saturday, it's the end of week";
    else
        cout << "No, it's not end of week.";

    // ---------------

    cout << "\n\nIs it weekend ?\n";
    if (isWeekEnd(Date1))
        cout << "Yes, it is a weekend.";
    else
        cout << "No, today is " << DayShortName(DayOfWeekOrder(Date1)) ;

    // -----------------

    cout << "\n\nIs it Business Day?\n";
    if (isBusinessDay(Date1))
        cout << "Yes it is a business day.";
    else
        cout << "Nom it is NOT a business day.";
    // ----------------------

    cout << "\n\nDays until end of week : "
 << DaysUntilEndOfWeek(Date1) << " Day(s).";
    //---------------------
    cout << "\nDays until end of month : "
    << DaysUntilEndOfMonth(Date1) << " Day(s).";
    //---------------------
    cout << "\nDays until end of year : "
    << DaysUntilEndOfYear(Date1) << " Day(s).";
    return 0;

}
