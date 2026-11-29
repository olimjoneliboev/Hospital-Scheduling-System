#include "UserManager.h"
#include "HospitalException.h"

UserManager::UserManager(FileManager *fileManager)
{
    if (fileManager == nullptr)
    {
        throw UserException("FileManager cannot be null.");
    }

    this->fileManager = fileManager;
    loadUsers();
}

UserManager::~UserManager()
{
    for (User *user : users)
    {
        delete user;
    }

    users.clear();
}

void UserManager::loadUsers()
{
    // Release previously loaded users before loading again.
    for (User *user : users)
    {
        delete user;
    }

    users = fileManager->loadUsers();
}

void UserManager::saveUsers() const
{
    fileManager->saveUsers(users);
}

int UserManager::generateUserId() const
{
    int highestId = 0;

    for (User *user : users)
    {
        if (user->getId() > highestId)
        {
            highestId = user->getId();
        }
    }

    return highestId + 1;
}

void UserManager::addUser(User *user)
{
    if (user == nullptr)
    {
        throw UserException("Cannot add an empty user.");
    }

    if (isUsernameTaken(user->getUsername()))
    {
        throw UserException("This username is already taken.");
    }

    if (findUserById(user->getId()) != nullptr)
    {
        throw UserException("This user ID already exists.");
    }

    users.push_back(user);

    try
    {
        saveUsers();
    }
    catch (...)
    {
        users.pop_back();
        throw;
    }
}

User *UserManager::findUserById(int id) const
{
    for (User *user : users)
    {
        if (user->getId() == id)
        {
            return user;
        }
    }

    return nullptr;
}

User *UserManager::findUserByUsername(
    const string &username) const
{
    for (User *user : users)
    {
        if (user->getUsername() == username)
        {
            return user;
        }
    }

    return nullptr;
}

bool UserManager::isUsernameTaken(
    const string &username) const
{
    return findUserByUsername(username) != nullptr;
}

vector<Doctor *> UserManager::getAllDoctors() const
{
    vector<Doctor *> doctors;

    for (User *user : users)
    {
        Doctor *doctor = dynamic_cast<Doctor *>(user);

        if (doctor != nullptr)
        {
            doctors.push_back(doctor);
        }
    }

    return doctors;
}

vector<Patient *> UserManager::getAllPatients() const
{
    vector<Patient *> patients;

    for (User *user : users)
    {
        Patient *patient = dynamic_cast<Patient *>(user);

        if (patient != nullptr)
        {
            patients.push_back(patient);
        }
    }

    return patients;
}

void UserManager::updateDoctor(
    int doctorId,
    const string &specialization,
    const string &start,
    const string &end)
{
    Doctor *doctor = dynamic_cast<Doctor *>(
        findUserById(doctorId));

    if (doctor == nullptr)
    {
        throw UserException("Doctor not found.");
    }

    doctor->setSpecialization(specialization);
    doctor->setAvailability(start, end);

    saveUsers();
}

void UserManager::deactivateUser(int userId)
{
    User *user = findUserById(userId);

    if (user == nullptr)
    {
        throw UserException("User not found.");
    }

    if (user->role() == "Admin")
    {
        throw UserException("Admin accounts cannot be deactivated.");
    }

    user->deactivate();

    saveUsers();
}

void UserManager::activateUser(int userId)
{
    User *user = findUserById(userId);

    if (user == nullptr)
    {
        throw UserException("User not found.");
    }

    user->activate();

    saveUsers();
}

const vector<User *> &UserManager::getAllUsers() const
{
    return users;
}