#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <vector>

#include "User.h"
#include "Appointment.h"

using namespace std;

class FileManager
{
private:
    string usersFile;
    string appointmentsFile;

public:
    FileManager(
        string usersFile = "data/users.txt",
        string appointmentsFile = "data/appointments.txt");

    vector<User *> loadUsers() const;
    void saveUsers(const vector<User *> &users) const;

    vector<Appointment> loadAppointments() const;
    void saveAppointments(
        const vector<Appointment> &appointments) const;
};

#endif