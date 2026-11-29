#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <vector>
#include <string>

#include "User.h"
#include "Doctor.h"
#include "Patient.h"
#include "FileManager.h"

using namespace std;

class UserManager
{
private:
    vector<User *> users;
    FileManager *fileManager;

public:
    UserManager(FileManager *fileManager);
    ~UserManager();

    void addUser(User *user);

    User *findUserById(int id) const;
    User *findUserByUsername(string username) const;

    vector<Doctor *> getAllDoctors() const;
    vector<Patient *> getAllPatients() const;

    void updateDoctor(int doctorId, string specialization,
                      string availableStart, string availableEnd);

    void deactivateUser(int id);

    bool isUsernameTaken(string username) const;
};

#endif