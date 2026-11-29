#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <vector>
#include <string>

#include "User.h"
#include "Doctor.h"
#include "Patient.h"
#include "Admin.h"
#include "FileManager.h"

using namespace std;

class UserManager
{
private:
    vector<User *> users;
    FileManager *fileManager;

public:
    int generateUserId() const;
    UserManager(FileManager *fileManager);
    ~UserManager();

    void loadUsers();
    void saveUsers() const;

    void addUser(User *user);

    User *findUserById(int id) const;
    User *findUserByUsername(const string &username) const;

    bool isUsernameTaken(const string &username) const;

    vector<Doctor *> getAllDoctors() const;
    vector<Patient *> getAllPatients() const;

    void updateDoctor(
        int doctorId,
        const string &specialization,
        const string &start,
        const string &end);

    void deactivateUser(int userId);
    void activateUser(int userId);

    const vector<User *> &getAllUsers() const;
};

#endif