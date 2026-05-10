#include "Bill.h"

Bill::Bill()
{
    billId = 0;
    patientId = 0;
    appointmentId = 0;
    amount = 0.0f;
    status[0] = '\0';
    date[0] = '\0';
    patientName[0] = '\0';
}

Bill::Bill(int bid, int pid, int aid, float amount,
    const char* status, const char* date)
{
    billId = bid;
    patientId = pid;
    appointmentId = aid;
    this->amount = amount;

    int i = 0;
    while (status[i] != '\0' && i < 14)
    {
        this->status[i] = status[i]; i++;
    }
    this->status[i] = '\0';

    i = 0;
    while (date[i] != '\0' && i < 14)
    {
        this->date[i] = date[i]; i++;
    }
    this->date[i] = '\0';

    patientName[0] = '\0';
}

int         Bill::getBillId()        const { return billId; }
int         Bill::getPatientId()     const { return patientId; }
int         Bill::getAppointmentId() const { return appointmentId; }
float       Bill::getAmount()        const { return amount; }
const char* Bill::getStatus()        const { return status; }
const char* Bill::getDate()          const { return date; }
const char* Bill::getPatientName()   const { return patientName; }

void Bill::setBillId(int id) { billId = id; }
void Bill::setAmount(float a) { amount = a; }

void Bill::setStatus(const char* s)
{
    int i = 0;
    while (s[i] != '\0' && i < 14) { status[i] = s[i]; i++; }
    status[i] = '\0';
}

void Bill::setPatientName(const char* n)
{
    int i = 0;
    while (n[i] != '\0' && i < 49) { patientName[i] = n[i]; i++; }
    patientName[i] = '\0';
}