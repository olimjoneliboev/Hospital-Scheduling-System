#include "Admin.h"

Admin::Admin(int id, string name, string username, string password)
    : User(id, name, username, password)
{
}

string Admin::role() const
{
    return "Admin";
}