//
// Created by User on 16/12/26.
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

bool isFirstDayInAMonth(stDate Date) {
    return Date.Day == 1;
}

bool isFirstMonthInAYear(short month) {
    return month == 1;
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

stDate DecreaseDateByOneDay(stDate date) {
    if (isFirstDayInAMonth(date) && isFirstMonthInAYear(date.Month)) {
        date.Year--;
        date.Month = 12;
        date.Day = 31;
    }else if (isFirstDayInAMonth(date)) {
        date.Month--;
        if (date.Day > NumberOfDaysInAMonth(date.Month, date.Year)) {
            date.Day = date.Month;
        }
    }else {
        date.Day--;
    }
    return date;
}

stDate DecreaseDateByXDays(short days, stDate date) {
    for (short i = 1; i <= days; i++) {
        date = DecreaseDateByOneDay(date);
    }
    return date;
}

stDate DecreaseDateByOneWeek(stDate date) {
    for (int i = 1; i <= 7; i++) {
        date = DecreaseDateByOneDay(date);
    }
    return date;
}

stDate DecreaseDateByXWeeks(short weeks, stDate date) {
    for (int i = 1; i <= weeks; i++) {
        date = DecreaseDateByOneWeek(date);
    }
    return date;
}

stDate DecreaseDateByOneMonth(stDate date) {
    if (date.Month == 1) {
        date.Month = 12;
        date.Year--;
    }else {
        date.Month -= 1;
    }

    short NumberOfDaysInCurrentMonth = NumberOfDaysInAMonth(date.Month, date.Year);
    if (date.Day > NumberOfDaysInCurrentMonth) {
        date.Day = NumberOfDaysInCurrentMonth;
    }
    return date;
}

stDate DecreaseDateByXMonths(short months, stDate date) {
    for (int i = 1; i <= months; i++) {
        date = DecreaseDateByOneMonth(date);
    }
    return date;
}

stDate DecreaseDateByOneYear(stDate date) {
    date.Year--;

    short NumberOfDaysInCurrentMonth = NumberOfDaysInAMonth(date.Month, date.Year);
    if (date.Day > NumberOfDaysInCurrentMonth) {
        date.Day = NumberOfDaysInCurrentMonth;
    }
    return date;
}

stDate DecreaseDateByXYears(short years, stDate Date) {
    for (int i = 1; i <= years; i++) {
        Date = DecreaseDateByOneYear(Date);
    }
    return Date;
}

stDate DecreaseDateByXYearsFaster(short years, stDate Date) {
    Date.Year -= years;
    return Date;
}

stDate DecreaseDateByOneDecade(stDate date) {
    date.Year -= 10;
    return date;
}

stDate DecreaseDateByXDecades(short decades, stDate date) {
    for (int i = 0; i <= decades * 10; i++) {
        date = DecreaseDateByOneYear(date);
    }
    return date;
}

stDate DecreaseDateByXDecadesFaster(short decades, stDate date) {
    date.Year -= decades * 10;
    return date;
}

stDate DecreaseDateByOneCentury(stDate date) {
    date.Year -= 100;
    return date;
}

stDate DecreaseDateByOneMillennium(stDate date) {
    date.Year -= 1000;
    return date;
}

int main() {
    stDate Date1 = ReadFullDate();
    cout << "\nDate After: \n";
    Date1 = DecreaseDateByOneDay(Date1);
    cout << "\n01-Adding one day is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByXDays(10, Date1);
    cout << "\n02-Adding 10 days is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByOneWeek(Date1);
    cout << "\n03-Adding one week is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByXWeeks(10, Date1);
    cout << "\n04-Adding 10 weeks is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByOneMonth(Date1);
    cout << "\n05-Adding one month is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByXMonths(10, Date1);
    cout << "\n06-Adding 5 months is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByOneYear(Date1);
    cout << "\n07-Adding one year is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByXYears(10, Date1);
    cout << "\n08-Adding 10 Years is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByXYearsFaster(10, Date1);
    cout << "\n09-Adding 10 Years (faster) is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByOneDecade(Date1);
    cout << "\n10-Adding one Decade is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByXDecades(10, Date1);
    cout << "\n11-Adding 10 Decades is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByXDecadesFaster(10, Date1);
    cout << "\n12-Adding 10 Decade (faster) is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByOneCentury(Date1);
    cout << "\n13-Adding One Century is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = DecreaseDateByOneMillennium(Date1);
    cout << "\n14-Adding One Millennium is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
    return 0;
}
