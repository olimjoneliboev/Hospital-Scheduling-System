
#include "AppointmentManager.h"
#include "HospitalException.h"
#include "Utilities.h"

AppointmentManager::AppointmentManager(
    UserManager *userManager,
    FileManager *fileManager)
{
    if (userManager == nullptr || fileManager == nullptr)
    {
        throw AppointmentException(
            "UserManager and FileManager cannot be null.");
    }

    this->userManager = userManager;
    this->fileManager = fileManager;

    loadAppointments();
}

void AppointmentManager::loadAppointments()
{
    appointments = fileManager->loadAppointments();
}

void AppointmentManager::saveAppointments() const
{
    fileManager->saveAppointments(appointments);
}

int AppointmentManager::generateAppointmentId() const
{
    int highestId = 0;

    for (const Appointment &appointment : appointments)
    {
        if (appointment.getId() > highestId)
        {
            highestId = appointment.getId();
        }
    }

    return highestId + 1;
}

bool AppointmentManager::isSlotBooked(
    int doctorId,
    const string &date,
    const string &time) const
{
    for (const Appointment &appointment : appointments)
    {
        if (appointment.getDoctorId() == doctorId &&
            appointment.getDate() == date &&
            appointment.getTime() == time &&
            appointment.getStatus() == AppointmentStatus::Scheduled)
        {
            return true;
        }
    }

    return false;
}

vector<string> AppointmentManager::getAvailableSlots(
    int doctorId,
    const string &date) const
{
    if (!Utilities::isValidDate(date))
    {
        throw AppointmentException("Invalid appointment date.");
    }

    Doctor *doctor = dynamic_cast<Doctor *>(
        userManager->findUserById(doctorId));

    if (doctor == nullptr || !doctor->getIsActive())
    {
        throw AppointmentException(
            "Doctor not found or account is inactive.");
    }

    vector<string> slots = Utilities::generateTimeSlots(
        doctor->getAvailableStart(),
        doctor->getAvailableEnd());

    vector<string> availableSlots;

    for (const string &slot : slots)
    {
        if (!isSlotBooked(doctorId, date, slot))
        {
            availableSlots.push_back(slot);
        }
    }

    return availableSlots;
}

void AppointmentManager::bookAppointment(
    int patientId,
    int doctorId,
    const string &date,
    const string &time)
{
    Patient *patient = dynamic_cast<Patient *>(
        userManager->findUserById(patientId));

    if (patient == nullptr || !patient->getIsActive())
    {
        throw AppointmentException(
            "Patient not found or account is inactive.");
    }

    Doctor *doctor = dynamic_cast<Doctor *>(
        userManager->findUserById(doctorId));

    if (doctor == nullptr || !doctor->getIsActive())
    {
        throw AppointmentException(
            "Doctor not found or account is inactive.");
    }

    if (!Utilities::isValidDate(date))
    {
        throw AppointmentException("Invalid appointment date.");
    }

    if (!Utilities::isValidTime(time))
    {
        throw AppointmentException("Invalid appointment time.");
    }

    vector<string> availableSlots = getAvailableSlots(
        doctorId,
        date);

    bool slotAvailable = false;

    for (const string &slot : availableSlots)
    {
        if (slot == time)
        {
            slotAvailable = true;
            break;
        }
    }

    if (!slotAvailable)
    {
        throw AppointmentException(
            "This appointment slot is not available.");
    }

    Appointment appointment(
        generateAppointmentId(),
        patientId,
        doctorId,
        date,
        time);

    appointments.push_back(appointment);

    try
    {
        saveAppointments();
    }
    catch (...)
    {
        appointments.pop_back();
        throw;
    }
}

void AppointmentManager::cancelAppointment(
    int appointmentId,
    int patientId)
{
    for (Appointment &appointment : appointments)
    {
        if (appointment.getId() == appointmentId)
        {

            if (appointment.getPatientId() != patientId)
            {
                throw AppointmentException(
                    "You can only cancel your own appointments.");
            }

            if (appointment.getStatus() !=
                AppointmentStatus::Scheduled)
            {
                throw AppointmentException(
                    "This appointment cannot be cancelled.");
            }

            appointment.cancel();
            saveAppointments();
            return;
        }
    }

    throw AppointmentException("Appointment not found.");
}

void AppointmentManager::cancelAppointmentByAdmin(
    int appointmentId)
{
    for (Appointment &appointment : appointments)
    {
        if (appointment.getId() == appointmentId)
        {

            if (appointment.getStatus() !=
                AppointmentStatus::Scheduled)
            {
                throw AppointmentException(
                    "This appointment cannot be cancelled.");
            }

            appointment.cancel();
            saveAppointments();
            return;
        }
    }

    throw AppointmentException("Appointment not found.");
}

void AppointmentManager::completeAppointment(
    int appointmentId,
    int doctorId)
{
    for (Appointment &appointment : appointments)
    {
        if (appointment.getId() == appointmentId)
        {

            if (appointment.getDoctorId() != doctorId)
            {
                throw AppointmentException(
                    "You can only complete your own appointments.");
            }

            if (appointment.getStatus() !=
                AppointmentStatus::Scheduled)
            {
                throw AppointmentException(
                    "This appointment cannot be completed.");
            }

            appointment.complete();
            saveAppointments();
            return;
        }
    }

    throw AppointmentException("Appointment not found.");
}

vector<Appointment> AppointmentManager::getPatientAppointments(
    int patientId) const
{
    vector<Appointment> result;

    for (const Appointment &appointment : appointments)
    {
        if (appointment.getPatientId() == patientId)
        {
            result.push_back(appointment);
        }
    }

    return result;
}

vector<Appointment> AppointmentManager::getDoctorAppointments(
    int doctorId) const
{
    vector<Appointment> result;

    for (const Appointment &appointment : appointments)
    {
        if (appointment.getDoctorId() == doctorId)
        {
            result.push_back(appointment);
        }
    }

    return result;
}

vector<Appointment> AppointmentManager::getAllAppointments() const
{
    return appointments;
}
