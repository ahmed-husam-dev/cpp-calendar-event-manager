#include "Calendar.h"

void Calendar::Run()
{
    char choice;
    do
    {
        Draw();
        ShowOptions();
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << endl;
        switch (choice)
        {
        case 'N':
            NextMonth();
            break;
        case 'P':
            PreviousMonth();
            break;
        case 'C':
            InputYearMonth();
            break;
        case 'A':
            CreateEvent();
            break;
        case 'L':
            ListEvents();
            break;
        case 'D':
            DeleteEvent();
            break;
        case 'S':
            SaveToFile();
            break;
        case 'R':
            LoadFromFile();
            break;
        case 'Q':
            cout << "Exiting the program.\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }

        cout << endl;
    } while (choice != 'Q');
}

void Calendar::Draw()
{
    cout << "=============================\n";
    cout << "      " << GetMonthName(currentDate.GetMonth()) << " " << currentDate.GetYear() << "\n";
    cout << "=============================\n";

    cout << "Sun  Mon  Tue  Wed  Thu  Fri  Sat\n";

    int daysInMonth = GetDaysInMonth(currentDate.GetYear(), currentDate.GetMonth());
    int firstWeekDay = GetWeekDay(currentDate.GetYear(), currentDate.GetMonth(), 1);

    for (int i = 0; i < firstWeekDay; ++i)
    {
        cout << "     ";
    }

    for (int day = 1; day <= daysInMonth; ++day)
    {
        cout << setw(2) << day << "   ";
        if ((firstWeekDay + day) % 7 == 0)
        {
            cout << "\n";
        }
    }

    cout << "\n";
}

void Calendar::ShowOptions()
{
    cout << "Menu:\n";
    cout << "N: Show the calendar for the next month\n";
    cout << "P: Show the calendar for the previous month\n";
    cout << "C: Input year and month to show the calendar\n";
    cout << "A: Input year/month/day and description to add an event\n";
    cout << "L: Show all events\n";
    cout << "D: Input event ID to delete an event\n";
    cout << "S: Input file name to save events\n";
    cout << "R: Input file name to load events\n";
    cout << "Q: Quit the program\n";
}

string Calendar::GetMonthName(int month)
{
    switch (month)
    {
    case 1:
        return "January";
    case 2:
        return "February";
    case 3:
        return "March";
    case 4:
        return "April";
    case 5:
        return "May";
    case 6:
        return "June";
    case 7:
        return "July";
    case 8:
        return "August";
    case 9:
        return "September";
    case 10:
        return "October";
    case 11:
        return "November";
    case 12:
        return "December";
    default:
        return "";
    }
}

int Calendar::GetDaysInMonth(int year, int month)
{
    static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int days = daysInMonth[month - 1];

    if (month == 2 && IsLeapYear(year))
    {
        days++;
    }

    return days;
}

bool Calendar::IsLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Calendar::GetWeekDay(int year, int month, int day)
{
    int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    year -= month < 3;
    return (year + year / 4 - year / 100 + year / 400 + t[month - 1] + day) % 7;
}

void Calendar::NextMonth()
{
    if (currentDate.GetMonth() == 12)
    {
        currentDate = Date{currentDate.GetYear() + 1, 1, 1};
    }
    else
    {
        currentDate = Date{currentDate.GetYear(), currentDate.GetMonth() + 1, 1};
    }
}

void Calendar::PreviousMonth()
{
    if (currentDate.GetMonth() == 1)
    {
        currentDate = Date{currentDate.GetYear() - 1, 12, 1};
    }
    else
    {
        currentDate = Date{currentDate.GetYear(), currentDate.GetMonth() - 1, 1};
    }
}

void Calendar::InputYearMonth()
{
    int year, month;
    cout << "Enter year: ";
    cin >> year;
    cout << "Enter month: ";
    cin >> month;

    if (IsValidDate(year, month, 1))
    {
        currentDate = Date{year, month, 1};
    }
    else
    {
        cout << "Invalid year/month. Please try again.\n";
    }
}

bool Calendar::IsValidDate(int year, int month, int day)
{
    if (year < 1 || month < 1 || month > 12 || day < 1 || day > GetDaysInMonth(year, month))
    {
        return false;
    }
    return true;
}

void Calendar::CreateEvent()
{
    int year, month, day;
    string description;

    cout << "Enter year: ";
    cin >> year;
    cout << "Enter month: ";
    cin >> month;
    cout << "Enter day: ";
    cin >> day;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (IsValidDate(year, month, day))
    {
        cout << "Enter event description: ";
        getline(cin, description);

        Event event(Date{year, month, day}, description);
        events.push_back(event);

        cout << "Event added successfully.\n";
    }
    else
    {
        cout << "Invalid year/month/day. Event creation failed.\n";
    }
}

void Calendar::ListEvents()
{
    std::cout << "Events:\n";
    for (size_t i = 0; i < events.size(); ++i)
    {
        Event event = events[i];
        Date date = event.GetDate();

        std::cout << "ID: " << (i + 1) << "\n";
        std::cout << "Date: " << date.GetYear() << "/" << date.GetMonth() << "/" << date.GetDay() << "\n";
        std::cout << "Description: " << event.GetDescription() << "\n\n";
    }
}

void Calendar::DeleteEvent()
{
    int eventId;
    cout << "Enter event ID to delete: ";
    cin >> eventId;

    if (eventId >= 1 && eventId <= static_cast<int>(events.size()))
    {
        events.erase(events.begin() + (eventId - 1));
        cout << "Event deleted successfully.\n";
    }
    else
    {
        cout << "Invalid event ID. Deletion failed.\n";
    }
}

void Calendar::SaveToFile()
{
    string fileName;
    cout << "Enter file name to save events: ";
    cin >> fileName;

    ofstream file(fileName);
    if (file.is_open())
    {
        for (Event &event : events)
        {
            Date date = event.GetDate();
            file << date.GetYear() << " " << date.GetMonth() << " " << date.GetDay() << " " << event.GetDescription() << "\n";
        }
        file.close();
        cout << "Events saved to file successfully.\n";
    }
    else
    {
        cout << "Unable to open the file for saving.\n";
    }
}

void Calendar::LoadFromFile()
{
    string fileName;
    cout << "Enter file name to load events: ";
    cin >> fileName;

    ifstream file(fileName);
    if (file.is_open())
    {
        events.clear();
        int year, month, day;
        string description;

        while (file >> year >> month >> day)
        {
            getline(file >> ws, description);
            events.push_back(Event(Date{year, month, day}, description));
        }

        file.close();
        cout << "Events loaded from file successfully.\n";
    }
    else
    {
        cout << "Unable to open the file for loading.\n";
    }
}
