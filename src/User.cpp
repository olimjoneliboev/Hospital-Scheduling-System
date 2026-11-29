#include "User.h"

User::User(int id, string name, string username, string password)
{
    this->id = id;
    this->name = name;
    this->username = username;
    this->password = password;
    this->isActive = true;
}

int User::getId() const
{
    return id;
}

string User::getName() const
{
    return name;
}

string User::getUsername() const
{
    return username;
}

string User::getPassword() const
{
    return password;
}

bool User::checkPassword(const string &password) const
{
    return this->password == password;
}

bool User::getIsActive() const
{
    return isActive;
}

void User::setActiveStatus(bool status)
{
    isActive = status;
}

void User::deactivate()
{
    isActive = false;
}

void User::activate()
{
    isActive = true;
}

User::~User()
{
}