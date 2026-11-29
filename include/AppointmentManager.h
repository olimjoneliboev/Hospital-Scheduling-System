#ifndef APPOINTMENTMANAGER_H
#define APPOINTMENTMANAGER_H

#include <vector>
#include <string>

#include "Appointment.h"
#include "UserManager.h"
#include "FileManager.h"

using namespace std;

class AppointmentManager {
private:
    vector<Appointment> appointments;
    UserManager* userManager;
    FileManager* fileManager;

    int generateAppointmentId() const;

    bool isSlotBooked(
        int doctorId,
        const string& date,
        const string& time
    ) const;

public:
    AppointmentManager(UserManager* userManager,
                       FileManager* fileManager);

    void loadAppointments();
    void saveAppointments() const;

    vector<string> getAvailableSlots(
        int doctorId,
        const string& date
    ) const;

    void bookAppointment(
        int patientId,
        int doctorId,
        const string& date,
        const string& time
    );

    void cancelAppointment(int appointmentId, int patientId);
    void cancelAppointmentByAdmin(int appointmentId);

    void completeAppointment(int appointmentId, int doctorId);

    vector<Appointment> getPatientAppointments(int patientId) const;
    vector<Appointment> getDoctorAppointments(int doctorId) const;
    vector<Appointment> getAllAppointments() const;
};

#endif