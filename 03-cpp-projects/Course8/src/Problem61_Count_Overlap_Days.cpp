//
// Created by User on 15/12/26.
//
#include <iostream>
using namespace std;

enum enDatesCompare{
    Before = -1, Equal = 0, After = 1
};

struct stDate {
    short Year;
    short Month;
    short Day;
};

struct stPeriod {
    stDate from;
    stDate To;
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

bool isLastDayInAMonth(stDate Date) {
    return (Date.Day == NumberOfDaysInAMonth(Date.Month, Date.Year));
}

bool isLastMonthInAYear(short month) {
    return month == 12;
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

    return enDatesCompare::After;
}

bool isOverLapPeriods(stPeriod &Period1, stPeriod &Period2) {
    // if (isDate1AfterDate2(Period1.from, Period2.To) || isDate1AfterDate2(Period2.from, Period1.To))
    //     return false;
    // return true;
    if (enCompareDates(Period1.from, Period2.To) == enDatesCompare::After
        ||
        enCompareDates(Period2.from, Period1.To) == enDatesCompare::After)
        return false;
    return true;

}

stDate ReadFullDate() {
    stDate date;
    date.Day = ReadDay();
    date.Month = ReadMonth();
    date.Year = ReadYear();

    return date;
}

stPeriod ReadFullPeriod() {
    stPeriod Period;
    Period.from = ReadFullDate();
    Period.To = ReadFullDate();
    return Period;
}

bool isDateWithinPeriod(stPeriod Period, stDate Date) {
    if (isDate1LessThanDate2(Period.from, Date) && isDate1LessThanDate2(Date, Period.To))
        return true;
    return false;
}

int GetDifferenceInDays(stDate Date1, stDate Date2, bool IncludeEndDay = false) {
    int days = 0;
    while (isDate1LessThanDate2(Date1, Date2)) {
        days++;
        Date1 = IncreaseDateByOneDay(Date1);
    }
    return IncludeEndDay ? ++days : days;
}

int PeriodLenghtInDays(stPeriod Period, bool includeEndDay = false) {
    return GetDifferenceInDays(Period.from, Period.To, includeEndDay);
}

int CountOverlapDays(stPeriod Period1, stPeriod Period2) {
    int len1 = PeriodLenghtInDays(Period1);
    int len2 = PeriodLenghtInDays(Period2);
    int OverLapDays = 0;

    if (!isOverLapPeriods(Period1, Period2))
        return 0;

    if (len1 < len2) {
        while (isDate1LessThanDate2(Period1.from, Period1.To)) {
            if (isDateWithinPeriod(Period2, Period1.from)) {
                OverLapDays++;
            }
            Period1.from = IncreaseDateByOneDay(Period1.from);
        }
    }else {
        while (isDate1LessThanDate2(Period2.from, Period2.To)) {
            if (isDateWithinPeriod(Period1, Period2.from)) {
                OverLapDays++;
            }
            Period2.from = IncreaseDateByOneDay(Period2.from);
        }
    }
    return OverLapDays;
}

int main() {
    cout << "\n\nEnter period1\n" << endl;
    stPeriod Period1 = ReadFullPeriod();
    cout << "\n\nEnter period2\n" << endl;
    stPeriod Period2 = ReadFullPeriod();

    cout << "\nOverlap Days Count Is: " << CountOverlapDays(Period1, Period2);
    return 0;
}
