
#include "HospitalException.h"

HospitalException::HospitalException(string message)
    : runtime_error(message)
{
}

LoginException::LoginException(string message)
    : HospitalException(message)
{
}

UserException::UserException(string message)
    : HospitalException(message)
{
}

AppointmentException::AppointmentException(string message)
    : HospitalException(message)
{
}
