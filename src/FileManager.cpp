
#include "FileManager.h"

#include "Admin.h"
#include "Doctor.h"
#include "Patient.h"
#include "HospitalException.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <filesystem>

using namespace std;

// Constructor
FileManager::FileManager(string usersFile, string appointmentsFile)
{
    this->usersFile = usersFile;
    this->appointmentsFile = appointmentsFile;
}

// Load all users from the text file
vector<User *> FileManager::loadUsers() const
{
    vector<User *> users;
    ifstream file(usersFile);

    if (!file.is_open())
    {
        return users;
    }

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        string type, idText, name, username;
        string password, activeText;
        string specialization, start, end;

        getline(ss, type, '|');
        getline(ss, idText, '|');
        getline(ss, name, '|');
        getline(ss, username, '|');
        getline(ss, password, '|');
        getline(ss, activeText, '|');

        if (type.empty() || idText.empty() ||
            name.empty() || username.empty() ||
            password.empty() ||
            (activeText != "0" && activeText != "1"))
        {
            continue;
        }

        try
        {
            int id = stoi(idText);

            User *user = nullptr;

            if (type == "Admin")
            {
                user = new Admin(id, name, username, password);
            }
            else if (type == "Patient")
            {
                user = new Patient(id, name, username, password);
            }
            else if (type == "Doctor")
            {
                getline(ss, specialization, '|');
                getline(ss, start, '|');
                getline(ss, end, '|');

                user = new Doctor(
                    id, name, username, password,
                    specialization, start, end);
            }

            if (user != nullptr)
            {
                user->setActiveStatus(activeText == "1");
                users.push_back(user);
            }
        }
        catch (const exception &)
        {
            continue;
        }
    }

    file.close();
    return users;
}

// Save all users to the text file
void FileManager::saveUsers(const vector<User *> &users) const
{
    ofstream file(usersFile);

    if (!file.is_open())
    {
        throw runtime_error("Unable to open users file.");
    }

    for (const User *user : users)
    {
        if (user == nullptr)
        {
            continue;
        }

        file << user->role() << "|"
             << user->getId() << "|"
             << user->getName() << "|"
             << user->getUsername() << "|"
             << user->getPassword() << "|"
             << (user->getIsActive() ? "1" : "0");

        const Doctor *doctor = dynamic_cast<const Doctor *>(user);

        if (doctor != nullptr)
        {
            file << "|"
                 << doctor->getSpecialization() << "|"
                 << doctor->getAvailableStart() << "|"
                 << doctor->getAvailableEnd();
        }

        file << "\n";
    }

    file.close();
}

// Load all appointments from the text file
vector<Appointment> FileManager::loadAppointments() const
{
    vector<Appointment> appointments;
    ifstream file(appointmentsFile);

    if (!file.is_open())
    {
        return appointments;
    }

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        string idText, patientText, doctorText;
        string date, time, status;

        getline(ss, idText, '|');
        getline(ss, patientText, '|');
        getline(ss, doctorText, '|');
        getline(ss, date, '|');
        getline(ss, time, '|');
        getline(ss, status, '|');

        try
        {
            Appointment appointment(
                stoi(idText),
                stoi(patientText),
                stoi(doctorText),
                date,
                time);

            if (status == "Cancelled")
            {
                appointment.cancel();
            }
            else if (status == "Completed")
            {
                appointment.complete();
            }
            else if (status != "Scheduled")
            {
                continue;
            }

            appointments.push_back(appointment);
        }
        catch (const exception &)
        {
            continue;
        }
    }

    file.close();
    return appointments;
}

// Save all appointments to the text file
void FileManager::saveAppointments(
    const vector<Appointment> &appointments) const
{

    ofstream file(appointmentsFile);

    if (!file.is_open())
    {
        throw runtime_error("Unable to open appointments file.");
    }

    for (const Appointment &appointment : appointments)
    {
        file << appointment.getId() << "|"
             << appointment.getPatientId() << "|"
             << appointment.getDoctorId() << "|"
             << appointment.getDate() << "|"
             << appointment.getTime() << "|"
             << appointment.getStatusString()
             << "\n";
    }

    file.close();
}
