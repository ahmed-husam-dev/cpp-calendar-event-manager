#ifndef DATE_H
#define DATE_H
#include <ctime>

class Date
{
private:
    int year;
    int month;
    int day;

public:
    Date();
    Date(int, int, int);
    void SetDate(int, int, int);
    int GetYear();
    int GetMonth();
    int GetDay();
    void SetYear(int);
    void SetMonth(int);
    void SetDay(int);
};

#endif