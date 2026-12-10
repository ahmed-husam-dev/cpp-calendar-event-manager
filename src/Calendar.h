#ifndef CALENDAR_H
#define CALENDAR_H
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <limits>
#include "Date.h"
#include "Event.h"
using namespace std;

class Calendar
{
private:
	Date currentDate;
	vector<Event> events;

public:
	void Run();

private:
	void Draw();
	void ShowOptions();
	string GetMonthName(int);
	int GetDaysInMonth(int, int);
	bool IsLeapYear(int);
	int GetWeekDay(int, int, int);
	void NextMonth();
	void PreviousMonth();
	void InputYearMonth();
	bool IsValidDate(int, int, int);
	void CreateEvent();
	void ListEvents();
	void DeleteEvent();
	void SaveToFile();
	void LoadFromFile();
};

#endif