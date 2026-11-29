#include "Doctor.h"
#include "Utilities.h"
#include "HospitalException.h"

Doctor::Doctor(int id, string name, string username, string password,
               string specialization, string availableStart, string availableEnd)
    : User(id, name, username, password)
{

    this->specialization = specialization;
    setAvailability(availableStart, availableEnd);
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
    if (!Utilities::isValidTime(start) ||
        !Utilities::isValidTime(end) ||
        start >= end)
    {

        throw UserException("Invalid doctor availability time.");
    }

    availableStart = start;
    availableEnd = end;
}

bool Doctor::isAvailable(const string &time) const
{
    if (!Utilities::isValidTime(time))
    {
        return false;
    }

    return time >= availableStart && time < availableEnd;
}