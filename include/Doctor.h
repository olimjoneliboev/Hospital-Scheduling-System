#ifndef DOCTOR_H
#define DOCTOR_H

#include "User.h"

class Doctor : public User
{
private:
    string specialization;
    string availableStart;
    string availableEnd;

public:
    Doctor(int id, string name, string username, string password,
           string specialization, string availableStart, string availableEnd);

    string role() const override;

    string getSpecialization() const;
    string getAvailableStart() const;
    string getAvailableEnd() const;

    void setSpecialization(string specialization);
    void setAvailability(string start, string end);

    bool isAvailable(string date, string time) const;
};

#endif