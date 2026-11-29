#include "Appointment.h"

Appointment::Appointment(int id, int patientId, int doctorId,
                         string date, string time)
{
    this->id = id;
    this->patientId = patientId;
    this->doctorId = doctorId;
    this->date = date;
    this->time = time;
    this->status = AppointmentStatus::Scheduled;
}

int Appointment::getId() const
{
    return id;
}

int Appointment::getPatientId() const
{
    return patientId;
}

int Appointment::getDoctorId() const
{
    return doctorId;
}

string Appointment::getDate() const
{
    return date;
}

string Appointment::getTime() const
{
    return time;
}

AppointmentStatus Appointment::getStatus() const
{
    return status;
}

string Appointment::getStatusString() const
{
    switch (status)
    {
    case AppointmentStatus::Scheduled:
        return "Scheduled";

    case AppointmentStatus::Cancelled:
        return "Cancelled";

    case AppointmentStatus::Completed:
        return "Completed";
    }

    return "Unknown";
}

void Appointment::cancel()
{
    if (status == AppointmentStatus::Scheduled)
    {
        status = AppointmentStatus::Cancelled;
    }
}

void Appointment::complete()
{
    if (status == AppointmentStatus::Scheduled)
    {
        status = AppointmentStatus::Completed;
    }
}