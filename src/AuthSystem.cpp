#include "AuthSystem.h"
#include "HospitalException.h"
#include "Patient.h"

AuthSystem::AuthSystem(UserManager *userManager)
{
    this->userManager = userManager;
    this->currentUser = nullptr;
}

void AuthSystem::registerPatient(string name, string username, string password)
{
    if (userManager == nullptr)
    {
        throw UserException("User manager is not available.");
    }

    if (name.empty() username.empty() password.empty())
    {
        throw UserException("All fields are required.");
    }

    if (userManager->isUsernameTaken(username))
    {
        throw UserException("Username already exists.");
    }

    int newId = 1001;

    while (userManager->findUserById(newId) != nullptr)
    {
        newId++;
    }

    Patient *patient = new Patient(newId, name, username, password);

    userManager->addUser(patient);
}

User *AuthSystem::login(string username, string password)
{
    if (userManager == nullptr)
    {
        throw LoginException("User manager is not available.");
    }

    User *user = userManager->findUserByUsername(username);

    if (user == nullptr)
    {
        throw LoginException("Invalid username or password.");
    }

    if (!user->getIsActive())
    {
        throw LoginException("This account has been deactivated.");
    }

    if (!user->checkPassword(password))
    {
        throw LoginException("Invalid username or password.");
    }

    currentUser = user;

    return currentUser;
}

void AuthSystem::logout()
{
    currentUser = nullptr;
}

User *AuthSystem::getCurrentUser() const
{
    return currentUser;
}
