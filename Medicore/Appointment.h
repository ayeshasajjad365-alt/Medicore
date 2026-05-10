#pragma once

class Appointment
{
private:
    int   appointmentId;
    int   patientId;
    int   doctorId;
    char  date[15];
    char  timeSlot[10];
    char  status[15];
    char  patientName[50];
    char  doctorName[50];
    char  specialization[50];
    float fee;

public:
    Appointment();
    Appointment(int aid, int pid, int did, const char* date,
        const char* timeSlot, const char* status, float fee);

    int         getAppointmentId() const;
    int         getPatientId()     const;
    int         getDoctorId()      const;
    const char* getDate()          const;
    const char* getTimeSlot()      const;
    const char* getStatus()        const;
    const char* getPatientName()   const;
    const char* getDoctorName()    const;
    const char* getSpecialization()const;
    float       getFee()           const;

    void setStatus(const char* s);
    void setPatientName(const char* n);
    void setDoctorName(const char* n);
    void setSpecialization(const char* s);
    void setFee(float f);

    bool operator==(const Appointment& other) const;

    // Required for Storage<T> findById
    int getId() const { return appointmentId; }
};