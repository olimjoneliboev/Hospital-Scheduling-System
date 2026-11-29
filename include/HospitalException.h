
#ifndef HOSPITALEXCEPTION_H
#define HOSPITALEXCEPTION_H

#include <stdexcept>
#include <string>

using namespace std;

class HospitalException : public runtime_error
{
public:
    HospitalException(string message);
};

class LoginException : public HospitalException
{
public:
    LoginException(string message);
};

class UserException : public HospitalException
{
public:
    UserException(string message);
};

class AppointmentException : public HospitalException
{
public:
    AppointmentException(string message);
};

#endif
