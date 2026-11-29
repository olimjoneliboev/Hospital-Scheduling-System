#ifndef MENU_H
#define MENU_H

#include "AuthSystem.h"
#include "UserManager.h"
#include "AppointmentManager.h"

class Menu
{
private:
    AuthSystem *authSystem;
    UserManager *userManager;
    AppointmentManager *appointmentManager;

    void guestMenu();
    void adminMenu(Admin *admin);
    void doctorMenu(Doctor *doctor);
    void patientMenu(Patient *patient);

    void loginMenu();
    void registerPatientMenu();

    void adminDoctorManagement();
    void adminUserManagement();
    void adminAppointmentManagement();

    void doctorAppointmentMenu(Doctor *doctor);

    void patientAppointmentMenu(Patient *patient);
    void patientBookingMenu(Patient *patient);

public:
    Menu(
        AuthSystem *authSystem,
        UserManager *userManager,
        AppointmentManager *appointmentManager);

    void run();
};

#endif