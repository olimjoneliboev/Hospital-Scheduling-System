# Hospital Scheduling System

A console-based Hospital Scheduling System developed in C++ using Object-Oriented Programming principles. The application supports three user roles — Admin, Doctor, and Patient — and stores application records in text files.

## Features

### Authentication and User Management

- Initial Admin account setup on the first launch.
- Secure role-based access to application menus.
- Public Patient registration.
- Admin-controlled Doctor account creation.
- User account activation and deactivation.

### Doctor Management

- Add and manage Doctor accounts.
- Set Doctor specialization.
- Configure daily appointment availability using start and end times.
- View registered Doctors.

### Appointment Management

- View available Doctors and appointment slots.
- Book appointments using fixed one-hour time slots.
- Prevent duplicate bookings for the same Doctor, date, and time.
- View appointments according to user role.
- Cancel appointments.
- Allow Doctors to complete their assigned appointments.
- Track appointment status: Scheduled, Cancelled, or Completed.

### Data Persistence

- Store user records in `data/users.txt`.
- Store appointment records in `data/appointments.txt`.
- Preserve records between application sessions.
- Centralize file operations through the FileManager class.

## Technologies

- C++
- C++17
- Standard Template Library (STL)
- File handling
- Object-Oriented Programming

## Project Structure

```text
Hospital-Scheduling-System/
├── Project Documentation/
│   └── version2-diagram.png
├── include/
│   ├── Admin.h
│   ├── Appointment.h
│   ├── AppointmentManager.h
│   ├── AuthSystem.h
│   ├── Doctor.h
│   ├── FileManager.h
│   ├── HospitalException.h
│   ├── Menu.h
│   ├── Patient.h
│   ├── User.h
│   ├── UserManager.h
│   └── Utilities.h
├── src/
│   ├── Admin.cpp
│   ├── Appointment.cpp
│   ├── AppointmentManager.cpp
│   ├── AuthSystem.cpp
│   ├── Doctor.cpp
│   ├── FileManager.cpp
│   ├── HospitalException.cpp
│   ├── main.cpp
│   ├── Menu.cpp
│   ├── Patient.cpp
│   ├── User.cpp
│   ├── UserManager.cpp
│   └── Utilities.cpp
├── data/
├── build/
├── .gitignore
├── Makefile
└── README.md
```

## Requirements

- A C++ compiler supporting C++17 (such as GCC or Clang).
- GNU Make (optional, for using the Makefile).

## Installation and Execution

### 1. Clone the repository

```bash
git clone https://github.com/olimjoneliboev/Hospital-Scheduling-System.git
cd Hospital-Scheduling-System
```

### 2. Build the application

Using Make:

```bash
make
```

### 3. Run the application

```bash
make run
```

### Manual compilation

If Make is unavailable:

```bash
mkdir -p data build

g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o build/hospital

./build/hospital
```

## First-Time Setup

On the first launch, the application asks the user to create the initial Admin account.

After setup:

- Admins can create Doctor accounts and manage the system.
- Patients can register through the public registration menu.
- Doctors and Patients can log in using their assigned credentials.

## Object-Oriented Design

The project demonstrates several OOP concepts:

- **Encapsulation:** Class data is managed through public methods.
- **Inheritance:** Admin, Doctor, and Patient derive from the abstract User class.
- **Abstraction:** The User class defines a common interface through the virtual role() method.
- **Polymorphism:** Different user types are handled through the common User interface.
- **Composition and collaboration:** Managers coordinate application operations through class relationships.
- **Exception handling:** Custom exceptions handle login, user, and appointment errors.

## Important Notes

- Application records are stored locally in text files under the `data/` directory.
- Do not delete the data files if you want to preserve registered users and appointments.
- This is an educational project. Passwords are stored as plain text, so the application is not intended for production use.

## Project Documentation

The UML class diagram is available in:

`Project Documentation/version2-diagram.png`

## Repository

GitHub: https://github.com/olimjoneliboev/Hospital-Scheduling-System

---

Developed as an Object-Oriented Programming II course project.
