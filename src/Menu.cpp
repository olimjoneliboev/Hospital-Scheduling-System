
#include "Menu.h"
#include "Utilities.h"
#include "HospitalException.h"

#include <iostream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

// Helper functions

namespace
{

    int readInt(const string &message)
    {
        string input;
        int number;

        cout << message;
        getline(cin, input);

        stringstream ss(input);

        if (!(ss >> number) || !(ss >> ws).eof())
        {
            cout << "\nInvalid input. Please enter a number.\n";
            return -1;
        }

        return number;
    }

    string readLine(const string &message)
    {
        string input;

        cout << message;
        getline(cin, input);

        return input;
    }

    void pauseMenu()
    {
        cout << "\nPress Enter to continue...";
        string input;
        getline(cin, input);
    }

    void displayAppointments(
        const vector<Appointment> &appointments)
    {
        if (appointments.empty())
        {
            cout << "\nNo appointments found.\n";
            return;
        }

        cout << "\nAPPOINTMENTS\n";
        cout << "----------------------------------------\n";

        for (const Appointment &appointment : appointments)
        {
            cout << "\nAppointment ID: " << appointment.getId();
            cout << "\nPatient ID: " << appointment.getPatientId();
            cout << "\nDoctor ID: " << appointment.getDoctorId();
            cout << "\nDate: " << appointment.getDate();
            cout << "\nTime: " << appointment.getTime();
            cout << "\nStatus: " << appointment.getStatusString();
            cout << "\n----------------------------------------\n";
        }
    }

}

// Constructor

Menu::Menu(
    AuthSystem *authSystem,
    UserManager *userManager,
    AppointmentManager *appointmentManager)
{
    if (authSystem == nullptr ||
        userManager == nullptr ||
        appointmentManager == nullptr)
    {
        throw HospitalException(
            "Menu dependencies cannot be null.");
    }

    this->authSystem = authSystem;
    this->userManager = userManager;
    this->appointmentManager = appointmentManager;
}

// Main application

void Menu::run()
{
    if (!authSystem->hasAdmin())
    {
        Utilities::clearScreen();

        cout << "\n";
        cout << "INITIAL SYSTEM SETUP\n";
        cout << "----------------------------------------\n\n";

        cout << "Create the first Admin account.\n\n";

        string name = readLine("Admin name: ");
        string username = readLine("Username: ");
        string password = readLine("Password: ");

        try
        {
            authSystem->createInitialAdmin(
                name,
                username,
                password);

            cout << "\nAdmin account created successfully!\n";
        }
        catch (const exception &e)
        {
            cout << "\nSetup failed: " << e.what() << "\n";
            return;
        }

        pauseMenu();
    }

    guestMenu();
}

// Guest menu

void Menu::guestMenu()
{
    while (true)
    {
        Utilities::clearScreen();

        cout << "\n";
        cout << "HOSPITAL SCHEDULING SYSTEM\n";
        cout << "----------------------------------------\n\n";

        cout << "1. Login\n";
        cout << "2. Patient Registration\n";
        cout << "3. Exit\n";

        cout << "\nChoose an option: ";

        int choice = readInt("");

        switch (choice)
        {
        case 1:
            loginMenu();
            break;

        case 2:
            registerPatientMenu();
            break;

        case 3:
            cout << "\nThank you for using the system!\n";
            return;

        default:
            cout << "\nInvalid option.\n";
            pauseMenu();
        }
    }
}

// Login

void Menu::loginMenu()
{
    Utilities::clearScreen();

    cout << "\n";
    cout << "LOGIN\n";
    cout << "----------------------------------------\n\n";

    string username = readLine("Username: ");
    string password = readLine("Password: ");

    try
    {
        User *user = authSystem->login(username, password);

        cout << "\nLogin successful. Welcome, "
             << user->getName() << "!\n";

        pauseMenu();

        if (Admin *admin = dynamic_cast<Admin *>(user))
        {
            adminMenu(admin);
        }
        else if (Doctor *doctor = dynamic_cast<Doctor *>(user))
        {
            doctorMenu(doctor);
        }
        else if (Patient *patient = dynamic_cast<Patient *>(user))
        {
            patientMenu(patient);
        }
    }
    catch (const exception &e)
    {
        cout << "\nLogin failed: " << e.what() << "\n";
        pauseMenu();
    }
}

// Patient registration

void Menu::registerPatientMenu()
{
    Utilities::clearScreen();

    cout << "\n";
    cout << "PATIENT REGISTRATION\n";
    cout << "----------------------------------------\n\n";

    string name = readLine("Full name: ");
    string username = readLine("Username: ");
    string password = readLine("Password: ");

    try
    {
        Patient *patient = authSystem->registerPatient(
            name,
            username,
            password);

        cout << "\nRegistration successful!\n";
        cout << "Your Patient ID: " << patient->getId() << "\n";
    }
    catch (const exception &e)
    {
        cout << "\nRegistration failed: " << e.what() << "\n";
    }

    pauseMenu();
}

// Admin menu

void Menu::adminMenu(Admin *admin)
{
    while (true)
    {
        Utilities::clearScreen();

        cout << "\n";
        cout << "ADMIN MENU\n";
        cout << "----------------------------------------\n\n";

        cout << "Welcome, " << admin->getName() << "\n\n";

        cout << "1. Doctor Management\n";
        cout << "2. User Management\n";
        cout << "3. Appointment Management\n";
        cout << "4. Logout\n";

        cout << "\nChoose an option: ";

        int choice = readInt("");

        switch (choice)
        {
        case 1:
            adminDoctorManagement();
            break;

        case 2:
            adminUserManagement();
            break;

        case 3:
            adminAppointmentManagement();
            break;

        case 4:
            return;

        default:
            cout << "\nInvalid option.\n";
            pauseMenu();
        }
    }
}

// Admin doctor management

void Menu::adminDoctorManagement()
{
    while (true)
    {
        Utilities::clearScreen();

        cout << "\n";
        cout << "DOCTOR MANAGEMENT\n";
        cout << "----------------------------------------\n\n";

        cout << "1. Add Doctor\n";
        cout << "2. Update Doctor Information\n";
        cout << "3. Deactivate Doctor\n";
        cout << "4. View Doctors\n";
        cout << "5. Back\n";

        cout << "\nChoose an option: ";

        int choice = readInt("");

        try
        {
            if (choice == 1)
            {
                cout << "\nADD DOCTOR\n";
                cout << "----------------------------------------\n\n";

                string name = readLine("Doctor name: ");
                string username = readLine("Username: ");
                string password = readLine("Password: ");
                string specialization = readLine("Specialization: ");
                string start = readLine("Available from (HH:MM): ");
                string end = readLine("Available until (HH:MM): ");

                if (name.empty() || username.empty() ||
                    password.empty() || specialization.empty())
                {
                    throw UserException(
                        "All doctor information fields are required.");
                }

                if (userManager->isUsernameTaken(username))
                {
                    throw UserException(
                        "This username is already taken.");
                }

                Doctor *doctor = new Doctor(
                    userManager->generateUserId(),
                    name,
                    username,
                    password,
                    specialization,
                    start,
                    end);

                try
                {
                    userManager->addUser(doctor);
                }
                catch (...)
                {
                    delete doctor;
                    throw;
                }

                cout << "\nDoctor added successfully!\n";
                cout << "Doctor ID: " << doctor->getId() << "\n";
            }
            else if (choice == 2)
            {
                int id = readInt("Enter Doctor ID: ");

                Doctor *doctor = dynamic_cast<Doctor *>(
                    userManager->findUserById(id));

                if (doctor == nullptr)
                {
                    throw UserException("Doctor not found.");
                }

                string specialization =
                    readLine("New specialization: ");

                string start =
                    readLine("New availability start (HH:MM): ");

                string end =
                    readLine("New availability end (HH:MM): ");

                userManager->updateDoctor(
                    id,
                    specialization,
                    start,
                    end);

                cout << "\nDoctor information updated.\n";
            }
            else if (choice == 3)
            {
                int id = readInt("Enter Doctor ID: ");

                Doctor *doctor = dynamic_cast<Doctor *>(
                    userManager->findUserById(id));

                if (doctor == nullptr)
                {
                    throw UserException("Doctor not found.");
                }

                userManager->deactivateUser(id);

                cout << "\nDoctor account deactivated.\n";
            }
            else if (choice == 4)
            {
                vector<Doctor *> doctors = userManager->getAllDoctors();

                cout << "\nDOCTORS\n";
                cout << "----------------------------------------\n";

                for (Doctor *doctor : doctors)
                {
                    cout << "\nID: " << doctor->getId();
                    cout << "\nName: " << doctor->getName();
                    cout << "\nSpecialization: "
                         << doctor->getSpecialization();
                    cout << "\nAvailability: "
                         << doctor->getAvailableStart()
                         << " - "
                         << doctor->getAvailableEnd();
                    cout << "\nStatus: "
                         << (doctor->getIsActive() ? "Active" : "Inactive");
                    cout << "\n----------------------------------------\n";
                }

                if (doctors.empty())
                {
                    cout << "No doctors registered.\n";
                }
            }
            else if (choice == 5)
            {
                return;
            }
            else
            {
                cout << "\nInvalid option.\n";
            }
        }
        catch (const exception &e)
        {
            cout << "\nError: " << e.what() << "\n";
        }

        pauseMenu();
    }
}

// Admin user management

void Menu::adminUserManagement()
{
    while (true)
    {
        Utilities::clearScreen();

        cout << "\n";
        cout << "USER MANAGEMENT\n";
        cout << "----------------------------------------\n\n";

        cout << "1. View All Users\n";
        cout << "2. Deactivate User\n";
        cout << "3. Activate User\n";
        cout << "4. Back\n";

        cout << "\nChoose an option: ";

        int choice = readInt("");

        try
        {
            if (choice == 1)
            {
                cout << "\nALL USERS\n";
                cout << "----------------------------------------\n";

                for (User *user : userManager->getAllUsers())
                {
                    cout << "\nID: " << user->getId();
                    cout << "\nName: " << user->getName();
                    cout << "\nUsername: " << user->getUsername();
                    cout << "\nRole: " << user->role();
                    cout << "\nStatus: "
                         << (user->getIsActive() ? "Active" : "Inactive");
                    cout << "\n----------------------------------------\n";
                }
            }
            else if (choice == 2)
            {
                int id = readInt("Enter User ID to deactivate: ");

                userManager->deactivateUser(id);

                cout << "\nUser account deactivated.\n";
            }
            else if (choice == 3)
            {
                int id = readInt("Enter User ID to activate: ");

                userManager->activateUser(id);

                cout << "\nUser account activated.\n";
            }
            else if (choice == 4)
            {
                return;
            }
            else
            {
                cout << "\nInvalid option.\n";
            }
        }
        catch (const exception &e)
        {
            cout << "\nError: " << e.what() << "\n";
        }

        pauseMenu();
    }
}

// Admin appointment management

void Menu::adminAppointmentManagement()
{
    while (true)
    {
        Utilities::clearScreen();

        cout << "\n";
        cout << "APPOINTMENT MANAGEMENT\n";
        cout << "----------------------------------------\n\n";

        cout << "1. View All Appointments\n";
        cout << "2. Cancel Appointment\n";
        cout << "3. Back\n";

        cout << "\nChoose an option: ";

        int choice = readInt("");

        try
        {
            if (choice == 1)
            {
                displayAppointments(
                    appointmentManager->getAllAppointments());
            }
            else if (choice == 2)
            {
                int id = readInt("Enter Appointment ID: ");

                appointmentManager->cancelAppointmentByAdmin(id);

                cout << "\nAppointment cancelled successfully.\n";
            }
            else if (choice == 3)
            {
                return;
            }
            else
            {
                cout << "\nInvalid option.\n";
            }
        }
        catch (const exception &e)
        {
            cout << "\nError: " << e.what() << "\n";
        }

        pauseMenu();
    }
}

// Doctor menu

void Menu::doctorMenu(Doctor *doctor)
{
    while (true)
    {
        Utilities::clearScreen();

        cout << "\n";
        cout << "DOCTOR MENU\n";
        cout << "----------------------------------------\n\n";

        cout << "Welcome, Dr. " << doctor->getName() << "\n\n";

        cout << "1. View My Appointments\n";
        cout << "2. Complete Appointment\n";
        cout << "3. Logout\n";

        cout << "\nChoose an option: ";

        int choice = readInt("");

        if (choice == 1)
        {
            doctorAppointmentMenu(doctor);
        }
        else if (choice == 2)
        {
            try
            {
                int id = readInt("Enter Appointment ID: ");

                appointmentManager->completeAppointment(
                    id,
                    doctor->getId());

                cout << "\nAppointment marked as completed.\n";
            }
            catch (const exception &e)
            {
                cout << "\nError: " << e.what() << "\n";
            }

            pauseMenu();
        }
        else if (choice == 3)
        {
            return;
        }
        else
        {
            cout << "\nInvalid option.\n";
            pauseMenu();
        }
    }
}

// Doctor appointment menu

void Menu::doctorAppointmentMenu(Doctor *doctor)
{
    Utilities::clearScreen();

    cout << "\n";
    cout << "MY APPOINTMENTS\n";
    cout << "----------------------------------------\n";

    displayAppointments(
        appointmentManager->getDoctorAppointments(doctor->getId()));

    pauseMenu();
}

// Patient menu

void Menu::patientMenu(Patient *patient)
{
    while (true)
    {
        Utilities::clearScreen();

        cout << "\n";
        cout << "PATIENT MENU\n";
        cout << "----------------------------------------\n\n";

        cout << "Welcome, " << patient->getName() << "\n\n";

        cout << "1. View Available Doctors\n";
        cout << "2. Book Appointment\n";
        cout << "3. View My Appointments\n";
        cout << "4. Cancel Appointment\n";
        cout << "5. Logout\n";

        cout << "\nChoose an option: ";

        int choice = readInt("");

        if (choice == 1)
        {
            vector<Doctor *> doctors = userManager->getAllDoctors();

            cout << "\nAVAILABLE DOCTORS\n";
            cout << "----------------------------------------\n";

            bool found = false;

            for (Doctor *doctor : doctors)
            {
                if (!doctor->getIsActive())
                {
                    continue;
                }

                found = true;

                cout << "\nID: " << doctor->getId();
                cout << "\nName: " << doctor->getName();
                cout << "\nSpecialization: "
                     << doctor->getSpecialization();
                cout << "\nAvailability: "
                     << doctor->getAvailableStart()
                     << " - "
                     << doctor->getAvailableEnd();
                cout << "\n----------------------------------------\n";
            }

            if (!found)
            {
                cout << "No doctors are currently available.\n";
            }

            pauseMenu();
        }
        else if (choice == 2)
        {
            patientBookingMenu(patient);
        }
        else if (choice == 3)
        {
            patientAppointmentMenu(patient);
        }
        else if (choice == 4)
        {
            try
            {
                int id = readInt("Enter Appointment ID to cancel: ");

                appointmentManager->cancelAppointment(
                    id,
                    patient->getId());

                cout << "\nAppointment cancelled successfully.\n";
            }
            catch (const exception &e)
            {
                cout << "\nError: " << e.what() << "\n";
            }

            pauseMenu();
        }
        else if (choice == 5)
        {
            return;
        }
        else
        {
            cout << "\nInvalid option.\n";
            pauseMenu();
        }
    }
}

// Patient appointment menu

void Menu::patientAppointmentMenu(Patient *patient)
{
    Utilities::clearScreen();

    cout << "\n";
    cout << "MY APPOINTMENTS\n";
    cout << "----------------------------------------\n";

    displayAppointments(
        appointmentManager->getPatientAppointments(patient->getId()));

    pauseMenu();
}

// Patient booking menu

void Menu::patientBookingMenu(Patient *patient)
{
    Utilities::clearScreen();

    cout << "\n";
    cout << "BOOK APPOINTMENT\n";
    cout << "----------------------------------------\n";

    vector<Doctor *> doctors = userManager->getAllDoctors();

    cout << "\nAVAILABLE DOCTORS\n";

    bool found = false;

    for (Doctor *doctor : doctors)
    {
        if (!doctor->getIsActive())
        {
            continue;
        }

        found = true;

        cout << "\nID: " << doctor->getId();
        cout << " | Name: " << doctor->getName();
        cout << " | Specialization: "
             << doctor->getSpecialization();
    }

    if (!found)
    {
        cout << "\nNo doctors are currently available.\n";
        pauseMenu();
        return;
    }

    cout << "\n";

    try
    {
        int doctorId = readInt("\nEnter Doctor ID: ");

        string date = readLine("Appointment date (YYYY-MM-DD): ");

        vector<string> slots =
            appointmentManager->getAvailableSlots(doctorId, date);

        if (slots.empty())
        {
            cout << "\nNo available appointment slots.\n";
            pauseMenu();
            return;
        }

        cout << "\nAVAILABLE TIME SLOTS\n";
        cout << "----------------------------------------\n";

        for (const string &slot : slots)
        {
            cout << slot << "\n";
        }

        string time = readLine("\nChoose a time (HH:MM): ");

        appointmentManager->bookAppointment(
            patient->getId(),
            doctorId,
            date,
            time);

        cout << "\nAppointment booked successfully!\n";
    }
    catch (const exception &e)
    {
        cout << "\nBooking failed: " << e.what() << "\n";
    }

    pauseMenu();
}
