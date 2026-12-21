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

bool isLastDayInAMonth(stDate Date) {
    return (Date.Day == NumberOfDaysInAMonth(Date.Month, Date.Year));
}

bool isLastMonthInAYear(short month) {
    return month == 12;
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

stDate IncreaseDateByXDays(short days, stDate date) {
    for (short i = 1; i <= days; i++) {
        date = IncreaseDateByOneDay(date);
    }
    return date;
}

stDate IncreaseDateByOneWeek(stDate date) {
    for (int i = 1; i <= 7; i++) {
        date = IncreaseDateByOneDay(date);
    }
    return date;
}

stDate IncreaseDateByXWeeks(short weeks, stDate date) {
    for (int i = 1; i <= weeks; i++) {
        date = IncreaseDateByOneWeek(date);
    }
    return date;
}

stDate IncreaseDateByOneMonth(stDate date) {
    if (date.Month == 12) {
        date.Month = 1;
        date.Year++;
    }else {
        date.Month += 1;
    }

    short NumberOfDaysInCurrentMonth = NumberOfDaysInAMonth(date.Month, date.Year);
    if (date.Day > NumberOfDaysInCurrentMonth) {
        date.Day = NumberOfDaysInCurrentMonth;
    }
    return date;
}

stDate IncreaseDateByXMonths(short months, stDate date) {
    for (int i = 1; i <= months; i++) {
        date = IncreaseDateByOneMonth(date);
    }
    return date;
}

stDate IncreaseDateByOneYear(stDate date) {
    date.Year++;

    short NumberOfDaysInCurrentMonth = NumberOfDaysInAMonth(date.Month, date.Year);
    if (date.Day > NumberOfDaysInCurrentMonth) {
        date.Day = NumberOfDaysInCurrentMonth;
    }
    return date;
}

stDate IncreaseDateByXYears(short years, stDate Date) {
    for (int i = 1; i <= years; i++) {
        Date = IncreaseDateByOneYear(Date);
    }
    return Date;
}

stDate IncreaseDateByXYearsFaster(short years, stDate Date) {
    Date.Year += years;
    return Date;
}

stDate IncreaseDateByOneDecade(stDate date) {
    date.Year += 10;
    return date;
}

stDate IncreaseDateByXDecades(short decades, stDate date) {
    for (int i = 0; i <= decades * 10; i++) {
        date = IncreaseDateByOneYear(date);
    }
    return date;
}

stDate IncreaseDateByXDecadesFaster(short decades, stDate date) {
    date.Year += decades * 10;
    return date;
}

stDate IncreaseDateByOneCentury(stDate date) {
    date.Year += 100;
    return date;
}

stDate IncreaseDateByOneMillennium(stDate date) {
    date.Year += 1000;
    return date;
}

int main() {
    stDate Date1 = ReadFullDate();
    cout << "\nDate After: \n";
    Date1 = IncreaseDateByOneDay(Date1);
    cout << "\n01-Adding one day is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByXDays(10, Date1);
    cout << "\n02-Adding 10 days is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByOneWeek(Date1);
    cout << "\n03-Adding one week is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByXWeeks(10, Date1);
    cout << "\n04-Adding 10 weeks is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByOneMonth(Date1);
    cout << "\n05-Adding one month is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByXMonths(5, Date1);
    cout << "\n06-Adding 5 months is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByOneYear(Date1);
    cout << "\n07-Adding one year is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByXYears(10, Date1);
    cout << "\n08-Adding 10 Years is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByXYearsFaster(10, Date1);
    cout << "\n09-Adding 10 Years (faster) is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByOneDecade(Date1);
    cout << "\n10-Adding one Decade is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByXDecades(10, Date1);
    cout << "\n11-Adding 10 Decades is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByXDecadesFaster(10, Date1);
    cout << "\n12-Adding 10 Decade (faster) is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByOneCentury(Date1);
    cout << "\n13-Adding One Century is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;

    Date1 = IncreaseDateByOneMillennium(Date1);
    cout << "\n14-Adding One Millennium is: "
    << Date1.Day << "/" << Date1.Month << "/" << Date1.Year;
    return 0;
}
