#pragma once

class Prescription
{
private:
    int  prescriptionId;
    int  appointmentId;
    int  patientId;
    int  doctorId;
    char date[15];
    char medicines[500];
    char notes[300];
    char doctorName[50];
    char patientName[50];

public:
    Prescription();
    Prescription(int pid, int aid, int patId, int did,
        const char* date, const char* medicines,
        const char* notes);

    int         getPrescriptionId() const;
    int         getAppointmentId()  const;
    int         getPatientId()      const;
    int         getDoctorId()       const;
    const char* getDate()           const;
    const char* getMedicines()      const;
    const char* getNotes()          const;
    const char* getDoctorName()     const;
    const char* getPatientName()    const;

    void setPrescriptionId(int id);
    void setDoctorName(const char* n);
    void setPatientName(const char* n);
    void setMedicines(const char* m);
    void setNotes(const char* n);

    // Required for Storage<T>
    int getId() const { return prescriptionId; }
};