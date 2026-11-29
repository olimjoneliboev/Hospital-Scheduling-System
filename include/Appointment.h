#ifndef APPOINTMENT_H
#define APPOINTMENT_H

#include <string>

using namespace std;

enum class AppointmentStatus
{
    Scheduled,
    Cancelled,
    Completed
};

class Appointment
{
private:
    int id;
    int patientId;
    int doctorId;
    string date;
    string time;
    AppointmentStatus status;

public:
    Appointment(int id, int patientId, int doctorId,
                string date, string time);

    int getId() const;
    int getPatientId() const;
    int getDoctorId() const;

    string getDate() const;
    string getTime() const;

    AppointmentStatus getStatus() const;
    string getStatusString() const;

    void cancel();
    void complete();
};

#endif