#include "Date.h"

Date::Date(const int dayInput, const int monthInput, const int yearInput) : day(dayInput), month(monthInput), year(yearInput) {}

Date::Date() {
    day = 0;
    month = 0;
    year = 0;
}

void Date::setYear(const int yearInput) { year = yearInput; }
void Date::setMonth(const int monthInput) { month = monthInput; }
void Date::setDay(const int dayInput) { day = dayInput; }

string Date::getDate() const { return to_string(day) + "-0" + to_string(month) + "-" + to_string(year); }
int Date::getYear() const { return year; }
int Date::getMonth() const { return month; }
int Date::getDay() const { return day; }

bool Date::isLeapYear(const int year) { return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0); }

int Date::daysInMonth(const int month, const int year) {
    switch (month) {
        case 1: return 31;
        case 2: return isLeapYear(year) ? 29 : 28;
        case 3: return 31;
        case 4: return 30;
        case 5: return 31;
        case 6: return 30;
        case 7: return 31;
        case 8: return 31;
        case 9: return 30;
        case 10: return 31;
        case 11: return 30;
        case 12: return 31;
        default: return 0;
    }
}

void Date::addOneDay() {
    day++;
    if (day > daysInMonth(month, year)) {
        day = 1;
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }
}

ostream &operator<<(ostream &os, const Date &date) {
    os << "0" << date.getDay() << "-0" << date.getMonth() << "-" << date.getYear();
    return os;
}

istream &operator>>(istream &is, Date &date) {
    while (true) {
        cout << "Enter a year(xxxx): ";
        is >> date.year;
        if (!is.fail() && date.year > 1970 && date.year < 2026) break;
        is.clear();
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please read the rules." << endl;
    }
    while (true) {
        cout << "Enter a month(x from 1 to 12): ";
        is >> date.month;
        if (!is.fail() && (date.month >= 1 && date.month <= 12)) break;
        is.clear();
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please read the rules." << endl;
    }
    const int tempMonthDays = Date::daysInMonth(date.month, date.year);
    while (true) {
        cout << "Enter a day(from 1 to " << tempMonthDays << " days): ";
        is >> date.day;
        if (!is.fail() && date.day <= tempMonthDays && date.day > 0) break;
        is.clear();
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please read the rules" << endl;
    }
    cout << "Date was ridden successfully" << endl;
    return is;
}

bool Date::operator==(const Date &other) const { return year == other.year && month == other.month && day == other.day; }
bool Date::operator!=(const Date &other) const { return !(*this == other); }
bool Date::operator<(const Date &other) const { return year * 10000 + month * 100 + day < other.year * 10000 + other.month * 100 + other.day; }
bool Date::operator>(const Date &other) const { return year * 10000 + month * 100 + day > other.year * 10000 + other.month * 100 + other.day; }

Date &Date::operator++() { addOneDay(); return *this; }

void Date::operator+=(const Date &other) {
    day += other.day;
    month += other.month;
    year += other.year;

    while (day > daysInMonth(month, year)) {
        day -= daysInMonth(month, year);
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }
    while (month > 12) {
        month -= 12;
        year++;
    }
}

void Date::operator-=(const Date &other) {
    day -= other.day;
    month -= other.month;
    year -= other.year;

    while (day <= 0) {
        month--;
        if (month <= 0) {
            month = 12;
            year--;
        }
        day += daysInMonth(month, year);
    }
    while (month <= 0) {
        month += 12;
        year--;
    }
}

string Date::operator()() const { return to_string(day) + "-0" + to_string(month) + "-" + to_string(year) + "\n"; }

Date &Date::operator=(const Date &other) {
    if (*this != other) {
        this->year = other.year;
        this->month = other.month;
        this->day = other.day;
    }
    return *this;
}
