#ifndef EVENT_H
#define EVENT_H
#include <iostream>
#include <string>
#include "Date.h"
using namespace std;

class Event
{
private:
	Date date;
	string description;

public:
	Event(const Date &, const string &);
	Date GetDate();
	string GetDescription();
};

#endif