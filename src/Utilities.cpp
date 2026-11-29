#include "Utilities.h"

#include <iostream>
#include <cstdlib>
#include <cctype>
#include <sstream>
#include <iomanip>

namespace Utilities
{

    void clearScreen()
    {
        system("clear");
    }

    void pauseScreen()
    {
        cout << "\nPress Enter to continue...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

    bool isValidTime(const string &time)
    {
        if (time.length() != 5 || time[2] != ':')
        {
            return false;
        }

        if (!isdigit(time[0]) || !isdigit(time[1]) ||
            !isdigit(time[3]) || !isdigit(time[4]))
        {
            return false;
        }

        int hours = stoi(time.substr(0, 2));
        int minutes = stoi(time.substr(3, 2));

        return hours >= 0 && hours <= 23 &&
               minutes >= 0 && minutes <= 59;
    }

    bool isValidDate(const string &date)
    {
        if (date.length() != 10 ||
            date[4] != '-' || date[7] != '-')
        {
            return false;
        }

        for (int i = 0; i < 10; i++)
        {
            if (i != 4 && i != 7 && !isdigit(date[i]))
            {
                return false;
            }
        }

        int year = stoi(date.substr(0, 4));
        int month = stoi(date.substr(5, 2));
        int day = stoi(date.substr(8, 2));

        if (year < 1 || month < 1 || month > 12)
        {
            return false;
        }

        int daysInMonth[] = {
            31, 28, 31, 30, 31, 30,
            31, 31, 30, 31, 30, 31};

        bool leapYear = (year % 400 == 0) ||
                        (year % 4 == 0 && year % 100 != 0);

        if (leapYear)
        {
            daysInMonth[1] = 29;
        }

        return day >= 1 && day <= daysInMonth[month - 1];
    }

    vector<string> generateTimeSlots(
        const string &startTime,
        const string &endTime)
    {
        vector<string> slots;

        if (!isValidTime(startTime) || !isValidTime(endTime))
        {
            return slots;
        }

        int startMinutes =
            stoi(startTime.substr(0, 2)) * 60 +
            stoi(startTime.substr(3, 2));

        int endMinutes =
            stoi(endTime.substr(0, 2)) * 60 +
            stoi(endTime.substr(3, 2));

        for (int current = startMinutes;
             current + 60 <= endMinutes;
             current += 60)
        {

            int hours = current / 60;
            int minutes = current % 60;

            ostringstream formattedTime;
            formattedTime << setfill('0')
                          << setw(2) << hours << ":"
                          << setw(2) << minutes;

            slots.push_back(formattedTime.str());
        }

        return slots;
    }

}