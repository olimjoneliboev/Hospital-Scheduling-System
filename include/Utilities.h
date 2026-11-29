#ifndef UTILITIES_H
#define UTILITIES_H

#include <string>
#include <vector>

using namespace std;

namespace Utilities
{

    void clearScreen();
    void pauseScreen();

    bool isValidTime(const string &time);
    bool isValidDate(const string &date);

    vector<string> generateTimeSlots(
        const string &startTime,
        const string &endTime);

}

#endif