#pragma warning(disable: 4996)
#pragma once
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"
#include "FileHandler.h"
#include "Validator.h"
#include "Exceptions.h"
#include <ctime>

class HospitalSystem
{
private:
    Storage<Patient>      patients;
    Storage<Doctor>       doctors;
    Storage<Appointment>  appointments;
    Storage<Bill>         bills;
    Storage<Prescription> prescriptions;
    Admin                 admin;
    int                   loggedInId;
    char                  loggedInRole[20];

public:
    HospitalSystem();

    void loadAllData();
    void getTodayDate(char* buf);

    bool loginPatient(int id, const char* password);
    bool loginDoctor(int id, const char* password);
    bool loginAdmin(int id, const char* password);
    void logout();

    Patient* getLoggedInPatient();
    Doctor* getLoggedInDoctor();

    int  getDoctorsBySpec(const char* spec, Doctor** result, int maxResults);
    int  getAvailableSlots(int doctorId, const char* date, char slots[][10]);
    bool bookAppointment(int patientId, int doctorId,
        const char* date, const char* timeSlot);
    bool cancelAppointment(int patientId, int appointmentId);
    void topUpBalance(int patientId, float amount);
    bool payBill(int patientId, int billId);

    bool markComplete(int doctorId, int appointmentId);
    bool markNoShow(int doctorId, int appointmentId);
    bool writePrescription(int doctorId, int appointmentId,
        const char* medicines, const char* notes);

    bool addDoctor(const char* name, const char* spec,
        const char* contact, const char* password, float fee);
    bool removeDoctor(int doctorId);
    bool dischargePatient(int patientId);

    Storage<Patient>& getPatients();
    Storage<Doctor>& getDoctors();
    Storage<Appointment>& getAppointments();
    Storage<Bill>& getBills();
    Storage<Prescription>& getPrescriptions();
    Admin& getAdmin();

    void logSecurity(const char* role, const char* enteredId,
        const char* result);
};