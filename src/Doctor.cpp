#include "Doctor.h"

Doctor::Doctor(int id, string name, string username, string password,
               string specialization, string availableStart, string availableEnd)
    : User(id, name, username, password)
{

    this->specialization = specialization;
    this->availableStart = availableStart;
    this->availableEnd = availableEnd;
}

string Doctor::role() const
{
    return "Doctor";
}

string Doctor::getSpecialization() const
{
    return specialization;
}

string Doctor::getAvailableStart() const
{
    return availableStart;
}

string Doctor::getAvailableEnd() const
{
    return availableEnd;
}

void Doctor::setSpecialization(string specialization)
{
    this->specialization = specialization;
}

void Doctor::setAvailability(string start, string end)
{
    availableStart = start;
    availableEnd = end;
}

bool Doctor::isAvailable(string date, string time) const
{
    if (date.empty() || time.empty())
    {
        return false;
    }

    if (time < availableStart || time >= availableEnd)
    {
        return false;
    }

    return true;
}