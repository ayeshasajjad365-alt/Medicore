#pragma once

class Bill
{
private:
    int   billId;
    int   patientId;
    int   appointmentId;
    float amount;
    char  status[15];
    char  date[15];
    char  patientName[50];

public:
    Bill();
    Bill(int bid, int pid, int aid, float amount,
        const char* status, const char* date);

    int         getBillId()       const;
    int         getPatientId()    const;
    int         getAppointmentId()const;
    float       getAmount()       const;
    const char* getStatus()       const;
    const char* getDate()         const;
    const char* getPatientName()  const;

    void setStatus(const char* s);
    void setPatientName(const char* n);
    void setBillId(int id);
    void setAmount(float a);

    // Required for Storage<T>
    int getId() const { return billId; }
};