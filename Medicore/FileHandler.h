#pragma warning(disable: 4996)
#pragma once
#include <cstdio>
#include <ctime>
#include "Patient.h"
#include "Doctor.h"
#include "Admin.h"
#include "Appointment.h"
#include "Bill.h"
#include "Prescription.h"
#include "Storage.h"
#include "Validator.h"

class FileHandler
{
public:
    
    static void loadPatients(Storage<Patient>& storage);
    static void loadDoctors(Storage<Doctor>& storage);
    static void loadAdmin(Admin& admin);
    static void loadAppointments(Storage<Appointment>& storage);
    static void loadBills(Storage<Bill>& storage);
    static void loadPrescriptions(Storage<Prescription>& storage);

    static void savePatients(Storage<Patient>& storage);
    static void saveDoctors(Storage<Doctor>& storage);
    static void saveAppointments(Storage<Appointment>& storage);
    static void saveBills(Storage<Bill>& storage);
    static void savePrescriptions(Storage<Prescription>& storage);

    static void logSecurityEvent(const char* role,
        const char* enteredId,
        const char* result);

    static void dischargePatient(int patientId,
        Storage<Patient>& patients,
        Storage<Appointment>& appointments,
        Storage<Bill>& bills,
        Storage<Prescription>& prescriptions);
};