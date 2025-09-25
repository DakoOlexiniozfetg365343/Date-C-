#pragma once
#include <iostream>
#include <iomanip>
#include <sstream>
#include <limits>
using namespace std;

class Date {
private:
    int day = 0;
    int month = 0;
    int year = 0;

public:
    Date(const int dayInput, const int monthInput, const int yearInput);

    Date();

    void setYear(const int yearInput);

    void setMonth(const int monthInput);

    void setDay(const int dayInput);

    [[nodiscard]] string getDate() const;

    [[nodiscard]] int getYear() const;

    [[nodiscard]] int getMonth() const;

    [[nodiscard]] int getDay() const;

    static bool isLeapYear(const int year);

    static int daysInMonth(const int month, const int year);

    void addOneDay();

    bool operator==(const Date &other) const;

    bool operator!=(const Date &other) const;

    bool operator<(const Date &other) const;

    bool operator>(const Date &other) const;

    Date &operator++();

    void operator+=(const Date &other);

    void operator-=(const Date &other);

    string operator()() const;

    Date &operator=(const Date &other);

    friend ostream &operator<<(ostream &os, const Date &date);

    friend istream &operator>>(istream &is, Date &date);
};
