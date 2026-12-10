#include "Event.h"

Event::Event(const Date &date, const string &description) : date(date), description(description)
{
}

Date Event::GetDate()
{
    return date;
}

string Event::GetDescription()
{
    return description;
}