#ifndef AUTHSYSTEM_H
#define AUTHSYSTEM_H

#include <string>

#include "UserManager.h"
#include "User.h"

using namespace std;

class AuthSystem
{
private:
    UserManager *userManager;
    User *currentUser;

public:
    AuthSystem(UserManager *userManager);

    void registerPatient(string name, string username, string password);

    User *login(string username, string password);

    void logout();

    User *getCurrentUser() const;
};

#endif