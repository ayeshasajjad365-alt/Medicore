#include "Appointment.h"
#include "Validator.h"

Appointment::Appointment()
{
    appointmentId = 0;
    patientId = 0;
    doctorId = 0;
    fee = 0.0f;
    date[0] = '\0';
    timeSlot[0] = '\0';
    status[0] = '\0';
    patientName[0] = '\0';
    doctorName[0] = '\0';
    specialization[0] = '\0';
}

Appointment::Appointment(int aid, int pid, int did, const char* date,
    const char* timeSlot, const char* status, float fee)
{
    appointmentId = aid;
    patientId = pid;
    doctorId = did;
    this->fee = fee;

    int i = 0;
    while (date[i] != '\0' && i < 14)
    {
        this->date[i] = date[i]; i++;
    }
    this->date[i] = '\0';

    i = 0;
    while (timeSlot[i] != '\0' && i < 9)
    {
        this->timeSlot[i] = timeSlot[i]; i++;
    }
    this->timeSlot[i] = '\0';

    i = 0;
    while (status[i] != '\0' && i < 14)
    {
        this->status[i] = status[i]; i++;
    }
    this->status[i] = '\0';

    patientName[0] = '\0';
    doctorName[0] = '\0';
    specialization[0] = '\0';
}

int         Appointment::getAppointmentId()  const { return appointmentId; }
int         Appointment::getPatientId()      const { return patientId; }
int         Appointment::getDoctorId()       const { return doctorId; }
const char* Appointment::getDate()           const { return date; }
const char* Appointment::getTimeSlot()       const { return timeSlot; }
const char* Appointment::getStatus()         const { return status; }
const char* Appointment::getPatientName()    const { return patientName; }
const char* Appointment::getDoctorName()     const { return doctorName; }
const char* Appointment::getSpecialization() const { return specialization; }
float       Appointment::getFee()            const { return fee; }

void Appointment::setFee(float f) { fee = f; }

void Appointment::setStatus(const char* s)
{
    int i = 0;
    while (s[i] != '\0' && i < 14) { status[i] = s[i]; i++; }
    status[i] = '\0';
}

void Appointment::setPatientName(const char* n)
{
    int i = 0;
    while (n[i] != '\0' && i < 49) { patientName[i] = n[i]; i++; }
    patientName[i] = '\0';
}

void Appointment::setDoctorName(const char* n)
{
    int i = 0;
    while (n[i] != '\0' && i < 49) { doctorName[i] = n[i]; i++; }
    doctorName[i] = '\0';
}

void Appointment::setSpecialization(const char* s)
{
    int i = 0;
    while (s[i] != '\0' && i < 49) { specialization[i] = s[i]; i++; }
    specialization[i] = '\0';
}

bool Appointment::operator==(const Appointment& other) const
{
    if (doctorId != other.doctorId) return false;

    int i = 0;
    while (date[i] != '\0' && other.date[i] != '\0')
    {
        if (date[i] != other.date[i]) return false; i++;
    }
    if (date[i] != other.date[i]) return false;

    i = 0;
    while (timeSlot[i] != '\0' && other.timeSlot[i] != '\0')
    {
        if (timeSlot[i] != other.timeSlot[i]) return false; i++;
    }
    if (timeSlot[i] != other.timeSlot[i]) return false;

    bool thisCancelled = (status[0] == 'c' && status[1] == 'a');
    bool otherCancelled = (other.status[0] == 'c' && other.status[1] == 'a');
    return !thisCancelled && !otherCancelled;
}