#include "Patient.h"

Patient::Patient(int id, string name, string username, string password)
    : User(id, name, username, password)
{
}

string Patient::role() const
{
    return "Patient";
}