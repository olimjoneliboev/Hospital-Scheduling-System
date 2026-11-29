#include "UserManager.h"
#include "HospitalException.h"

UserManager::UserManager(FileManager *fileManager)
{
    this->fileManager = fileManager;

    if (fileManager != nullptr)
    {
        users = fileManager->loadUsers();
    }
}

UserManager::~UserManager()
{
    for (User *user : users)
    {
        delete user;
    }

    users.clear();
}

void UserManager::addUser(User *user)
{
    if (user == nullptr)
    {
        throw UserException("Invalid user.");
    }

    if (isUsernameTaken(user->getUsername()))
    {
        throw UserException("Username already exists.");
    }

    users.push_back(user);

    if (fileManager != nullptr)
    {
        fileManager->saveUsers(users);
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

User *UserManager::findUserByUsername(string username) const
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

vector<Doctor *> UserManager::getAllDoctors() const
{
    vector<Doctor *> doctors;

    for (User *user : users)
    {
        Doctor *doctor = dynamic_cast<Doctor *>(user);

        if (doctor != nullptr && doctor->getIsActive())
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

        if (patient != nullptr && patient->getIsActive())
        {
            patients.push_back(patient);
        }
    }

    return patients;
}

void UserManager::updateDoctor(int doctorId, string specialization,
                               string availableStart, string availableEnd)
{
    Doctor *doctor = dynamic_cast<Doctor *>(findUserById(doctorId));

    if (doctor == nullptr || !doctor->getIsActive())
    {
        throw UserException("Active doctor not found.");
    }

    doctor->setSpecialization(specialization);
    doctor->setAvailability(availableStart, availableEnd);

    if (fileManager != nullptr)
    {
        fileManager->saveUsers(users);
    }
}

void UserManager::deactivateUser(int id)
{
    User *user = findUserById(id);

    if (user == nullptr)
    {
        throw UserException("User not found.");
    }

    if (!user->getIsActive())
    {
        throw UserException("User is already deactivated.");
    }

    user->deactivate();

    if (fileManager != nullptr)
    {
        fileManager->saveUsers(users);
    }
}

bool UserManager::isUsernameTaken(string username) const
{
    return findUserByUsername(username) != nullptr;
}