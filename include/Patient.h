#ifndef PATIENT_H
#define PATIENT_H

#include "User.h"

class Patient : public User
{
public:
    Patient(int id, string name, string username, string password);

    string role() const override;
};

#endif