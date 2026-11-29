#include "AuthSystem.h"
#include "HospitalException.h"

AuthSystem::AuthSystem(UserManager *userManager)
{
    if (userManager == nullptr)
    {
        throw LoginException("UserManager cannot be null.");
    }

    this->userManager = userManager;
}

bool AuthSystem::hasAdmin() const
{
    for (User *user : userManager->getAllUsers())
    {
        if (user->role() == "Admin")
        {
            return true;
        }
    }

    return false;
}

Admin *AuthSystem::createInitialAdmin(
    const string &name,
    const string &username,
    const string &password)
{
    if (hasAdmin())
    {
        throw LoginException(
            "An Admin account already exists.");
    }

    if (name.empty() || username.empty() || password.empty())
    {
        throw LoginException(
            "All Admin registration fields are required.");
    }

    Admin *admin = new Admin(
        userManager->generateUserId(),
        name,
        username,
        password);

    try
    {
        userManager->addUser(admin);
    }
    catch (...)
    {
        delete admin;
        throw;
    }

    return admin;
}

User *AuthSystem::login(
    const string &username,
    const string &password) const
{
    if (username.empty() || password.empty())
    {
        throw LoginException(
            "Username and password are required.");
    }

    User *user = userManager->findUserByUsername(username);

    if (user == nullptr || !user->getIsActive())
    {
        throw LoginException(
            "Invalid username or password.");
    }

    if (!user->checkPassword(password))
    {
        throw LoginException(
            "Invalid username or password.");
    }

    return user;
}

Patient *AuthSystem::registerPatient(
    const string &name,
    const string &username,
    const string &password)
{
    if (name.empty() || username.empty() || password.empty())
    {
        throw UserException(
            "All patient registration fields are required.");
    }

    if (userManager->isUsernameTaken(username))
    {
        throw UserException(
            "This username is already taken.");
    }

    Patient *patient = new Patient(
        userManager->generateUserId(),
        name,
        username,
        password);

    try
    {
        userManager->addUser(patient);
    }
    catch (...)
    {
        delete patient;
        throw;
    }

    return patient;
}