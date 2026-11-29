#ifndef AUTHSYSTEM_H
#define AUTHSYSTEM_H

#include <string>

#include "UserManager.h"
#include "Admin.h"
#include "Patient.h"

using namespace std;

class AuthSystem
{
private:
    UserManager *userManager;

public:
    AuthSystem(UserManager *userManager);

    bool hasAdmin() const;

    Admin *createInitialAdmin(
        const string &name,
        const string &username,
        const string &password);

    User *login(
        const string &username,
        const string &password) const;

    Patient *registerPatient(
        const string &name,
        const string &username,
        const string &password);
};

#endif