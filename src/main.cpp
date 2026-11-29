
#include <iostream>
#include <exception>

#include "FileManager.h"
#include "UserManager.h"
#include "AuthSystem.h"
#include "AppointmentManager.h"
#include "Menu.h"

using namespace std;

int main()
{
    try
    {
        FileManager fileManager;

        UserManager userManager(&fileManager);

        AuthSystem authSystem(&userManager);

        AppointmentManager appointmentManager(
            &userManager,
            &fileManager);

        Menu menu(
            &authSystem,
            &userManager,
            &appointmentManager);

        menu.run();
    }
    catch (const exception &e)
    {
        cerr << "\nApplication error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
