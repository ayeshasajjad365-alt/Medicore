#include "Prescription.h"

Prescription::Prescription()
{
    prescriptionId = 0;
    appointmentId = 0;
    patientId = 0;
    doctorId = 0;
    date[0] = '\0';
    medicines[0] = '\0';
    notes[0] = '\0';
    doctorName[0] = '\0';
    patientName[0] = '\0';
}

Prescription::Prescription(int pid, int aid, int patId, int did,
    const char* date, const char* medicines,
    const char* notes)
{
    prescriptionId = pid;
    appointmentId = aid;
    patientId = patId;
    doctorId = did;

    int i = 0;
    while (date[i] != '\0' && i < 14)
    {
        this->date[i] = date[i]; i++;
    }
    this->date[i] = '\0';

    i = 0;
    while (medicines[i] != '\0' && i < 499)
    {
        this->medicines[i] = medicines[i]; i++;
    }
    this->medicines[i] = '\0';

    i = 0;
    while (notes[i] != '\0' && i < 299)
    {
        this->notes[i] = notes[i]; i++;
    }
    this->notes[i] = '\0';

    doctorName[0] = '\0';
    patientName[0] = '\0';
}

int         Prescription::getPrescriptionId() const { return prescriptionId; }
int         Prescription::getAppointmentId()  const { return appointmentId; }
int         Prescription::getPatientId()      const { return patientId; }
int         Prescription::getDoctorId()       const { return doctorId; }
const char* Prescription::getDate()           const { return date; }
const char* Prescription::getMedicines()      const { return medicines; }
const char* Prescription::getNotes()          const { return notes; }
const char* Prescription::getDoctorName()     const { return doctorName; }
const char* Prescription::getPatientName()    const { return patientName; }

void Prescription::setPrescriptionId(int id) { prescriptionId = id; }

void Prescription::setDoctorName(const char* n)
{
    int i = 0;
    while (n[i] != '\0' && i < 49) { doctorName[i] = n[i]; i++; }
    doctorName[i] = '\0';
}

void Prescription::setPatientName(const char* n)
{
    int i = 0;
    while (n[i] != '\0' && i < 49) { patientName[i] = n[i]; i++; }
    patientName[i] = '\0';
}

void Prescription::setMedicines(const char* m)
{
    int i = 0;
    while (m[i] != '\0' && i < 499) { medicines[i] = m[i]; i++; }
    medicines[i] = '\0';
}

void Prescription::setNotes(const char* n)
{
    int i = 0;
    while (n[i] != '\0' && i < 299) { notes[i] = n[i]; i++; }
    notes[i] = '\0';
}