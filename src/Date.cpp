#include "Date.h"

Date::Date()
{
    time_t t = time(0);
    struct tm *now = localtime(&t);
    year = now->tm_year + 1900;
    month = now->tm_mon + 1;
    day = now->tm_mday;
}

Date::Date(int year, int month, int day) : year(year), month(month), day(day)
{
}

void Date::SetDate(int year, int month, int day)
{
    this->year = year;
    this->month = month;
    this->day = day;
}

int Date::GetYear()
{
    return year;
}

int Date::GetMonth()
{
    return month;
}

int Date::GetDay()
{
    return day;
}

void Date::SetYear(int year)
{
    this->year = year;
}

void Date::SetMonth(int month)
{
    this->month = month;
}

void Date::SetDay(int day)
{
    this->day = day;
}
