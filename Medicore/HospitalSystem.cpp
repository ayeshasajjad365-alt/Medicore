#pragma warning(disable: 4996)
#include "HospitalSystem.h"

HospitalSystem::HospitalSystem()
{
    loggedInId = -1;
    loggedInRole[0] = '\0';
}

void HospitalSystem::loadAllData()
{
    FileHandler::loadPatients(patients);
    FileHandler::loadDoctors(doctors);
    FileHandler::loadAdmin(admin);
    FileHandler::loadAppointments(appointments);
    FileHandler::loadBills(bills);
    FileHandler::loadPrescriptions(prescriptions);
}

void HospitalSystem::getTodayDate(char* buf)
{
    time_t now = time(0);
    struct tm* t = localtime(&now);
    strftime(buf, 15, "%d-%m-%Y", t);
}

bool HospitalSystem::loginPatient(int id, const char* password)
{
    for (int i = 0; i < patients.size(); i++)
    {
        Patient* p = patients.get(i);
        if (p->getId() == id &&
            Validator::strEqual(p->getPassword(), password))
        {
            loggedInId = id;
            Validator::strCopy(loggedInRole, "Patient", 20);
            return true;
        }
    }
    return false;
}

bool HospitalSystem::loginDoctor(int id, const char* password)
{
    for (int i = 0; i < doctors.size(); i++)
    {
        Doctor* d = doctors.get(i);
        if (d->getId() == id &&
            Validator::strEqual(d->getPassword(), password))
        {
            loggedInId = id;
            Validator::strCopy(loggedInRole, "Doctor", 20);
            return true;
        }
    }
    return false;
}

bool HospitalSystem::loginAdmin(int id, const char* password)
{
    if (admin.getId() == id &&
        Validator::strEqual(admin.getPassword(), password))
    {
        loggedInId = id;
        Validator::strCopy(loggedInRole, "Admin", 20);
        return true;
    }
    return false;
}

void HospitalSystem::logout()
{
    loggedInId = -1;
    loggedInRole[0] = '\0';
}

Patient* HospitalSystem::getLoggedInPatient()
{
    if (loggedInId == -1) return nullptr;
    for (int i = 0; i < patients.size(); i++)
        if (patients.get(i)->getId() == loggedInId)
            return patients.get(i);
    return nullptr;
}

Doctor* HospitalSystem::getLoggedInDoctor()
{
    if (loggedInId == -1) return nullptr;
    for (int i = 0; i < doctors.size(); i++)
        if (doctors.get(i)->getId() == loggedInId)
            return doctors.get(i);
    return nullptr;
}

int HospitalSystem::getDoctorsBySpec(const char* spec,
    Doctor** result, int maxResults)
{
    int count = 0;
    for (int i = 0; i < doctors.size() && count < maxResults; i++)
        if (Validator::strEqualIgnoreCase(
            doctors.get(i)->getSpecialization(), spec))
            result[count++] = doctors.get(i);
    return count;
}

int HospitalSystem::getAvailableSlots(int doctorId,
    const char* date, char slots[][10])
{
    const char* all[8] = {
        "09:00","10:00","11:00","12:00",
        "13:00","14:00","15:00","16:00"
    };
    int count = 0;
    for (int i = 0; i < 8; i++)
    {
        bool taken = false;
        for (int j = 0; j < appointments.size(); j++)
        {
            Appointment* a = appointments.get(j);
            if (a->getDoctorId() == doctorId &&
                Validator::strEqual(a->getDate(), date) &&
                Validator::strEqual(a->getTimeSlot(), all[i]) &&
                !Validator::strEqual(a->getStatus(), "cancelled"))
            {
                taken = true; break;
            }
        }
        if (!taken) Validator::strCopy(slots[count++], all[i], 10);
    }
    return count;
}

bool HospitalSystem::bookAppointment(int patientId, int doctorId,
    const char* date, const char* timeSlot)
{
    Doctor* doc = nullptr;
    for (int i = 0; i < doctors.size(); i++)
        if (doctors.get(i)->getId() == doctorId)
        {
            doc = doctors.get(i); break;
        }
    if (!doc) return false;

    Patient* pat = nullptr;
    for (int i = 0; i < patients.size(); i++)
        if (patients.get(i)->getId() == patientId)
        {
            pat = patients.get(i); break;
        }
    if (!pat) return false;

    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment* a = appointments.get(i);
        if (a->getDoctorId() == doctorId &&
            Validator::strEqual(a->getDate(), date) &&
            Validator::strEqual(a->getTimeSlot(), timeSlot) &&
            !Validator::strEqual(a->getStatus(), "cancelled"))
            throw SlotUnavailableException("This slot is already taken.");
    }

    if (pat->getBalance() < doc->getFee())
        throw InsufficientFundsException("Insufficient balance.");

    *pat -= doc->getFee();

    int maxId = 0;
    for (int i = 0; i < appointments.size(); i++)
        if (appointments.get(i)->getAppointmentId() > maxId)
            maxId = appointments.get(i)->getAppointmentId();

    Appointment* apt = new Appointment(
        maxId + 1, patientId, doctorId, date, timeSlot, "pending", doc->getFee());
    apt->setPatientName(pat->getName());
    apt->setDoctorName(doc->getName());
    apt->setSpecialization(doc->getSpecialization());
    apt->setFee(doc->getFee());
    appointments.add(apt);

    int maxBillId = 0;
    for (int i = 0; i < bills.size(); i++)
        if (bills.get(i)->getBillId() > maxBillId)
            maxBillId = bills.get(i)->getBillId();

    char today[15]; getTodayDate(today);
    Bill* bill = new Bill(maxBillId + 1, patientId, maxId + 1,
        doc->getFee(), "unpaid", today);
    bill->setPatientName(pat->getName());
    bills.add(bill);

    FileHandler::saveAppointments(appointments);
    FileHandler::saveBills(bills);
    FileHandler::savePatients(patients);
    return true;
}

bool HospitalSystem::cancelAppointment(int patientId, int appointmentId)
{
    Appointment* apt = nullptr;
    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment* a = appointments.get(i);
        if (a->getAppointmentId() == appointmentId &&
            a->getPatientId() == patientId &&
            Validator::strEqual(a->getStatus(), "pending"))
        {
            apt = a; break;
        }
    }
    if (!apt) return false;

    Patient* pat = nullptr;
    for (int i = 0; i < patients.size(); i++)
        if (patients.get(i)->getId() == patientId)
        {
            pat = patients.get(i); break;
        }
    if (pat) *pat += apt->getFee();

    apt->setStatus("cancelled");
    for (int i = 0; i < bills.size(); i++)
        if (bills.get(i)->getAppointmentId() == appointmentId)
        {
            bills.get(i)->setStatus("cancelled"); break;
        }

    FileHandler::saveAppointments(appointments);
    FileHandler::saveBills(bills);
    FileHandler::savePatients(patients);
    return true;
}

void HospitalSystem::topUpBalance(int patientId, float amount)
{
    for (int i = 0; i < patients.size(); i++)
        if (patients.get(i)->getId() == patientId)
        {
            *patients.get(i) += amount;
            FileHandler::savePatients(patients);
            return;
        }
}

bool HospitalSystem::payBill(int patientId, int billId)
{
    Bill* bill = nullptr;
    for (int i = 0; i < bills.size(); i++)
    {
        Bill* b = bills.get(i);
        if (b->getBillId() == billId &&
            b->getPatientId() == patientId &&
            Validator::strEqual(b->getStatus(), "unpaid"))
        {
            bill = b; break;
        }
    }
    if (!bill) return false;

    Patient* pat = nullptr;
    for (int i = 0; i < patients.size(); i++)
        if (patients.get(i)->getId() == patientId)
        {
            pat = patients.get(i); break;
        }
    if (!pat) return false;

    if (pat->getBalance() < bill->getAmount())
        throw InsufficientFundsException("Insufficient balance.");

    *pat -= bill->getAmount();
    bill->setStatus("paid");
    FileHandler::saveBills(bills);
    FileHandler::savePatients(patients);
    return true;
}

bool HospitalSystem::markComplete(int doctorId, int appointmentId)
{
    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment* a = appointments.get(i);
        if (a->getAppointmentId() == appointmentId &&
            a->getDoctorId() == doctorId &&
            Validator::strEqual(a->getStatus(), "pending"))
        {
            a->setStatus("completed");
            FileHandler::saveAppointments(appointments);
            return true;
        }
    }
    return false;
}

bool HospitalSystem::markNoShow(int doctorId, int appointmentId)
{
    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment* a = appointments.get(i);
        if (a->getAppointmentId() == appointmentId &&
            a->getDoctorId() == doctorId &&
            Validator::strEqual(a->getStatus(), "pending"))
        {
            a->setStatus("noshow");
            for (int j = 0; j < bills.size(); j++)
                if (bills.get(j)->getAppointmentId() == appointmentId)
                {
                    bills.get(j)->setStatus("cancelled"); break;
                }
            FileHandler::saveAppointments(appointments);
            FileHandler::saveBills(bills);
            return true;
        }
    }
    return false;
}

bool HospitalSystem::writePrescription(int doctorId, int appointmentId,
    const char* medicines,
    const char* notes)
{
    Appointment* apt = nullptr;
    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment* a = appointments.get(i);
        if (a->getAppointmentId() == appointmentId &&
            a->getDoctorId() == doctorId &&
            Validator::strEqual(a->getStatus(), "completed"))
        {
            apt = a; break;
        }
    }
    if (!apt) return false;

    for (int i = 0; i < prescriptions.size(); i++)
        if (prescriptions.get(i)->getAppointmentId() == appointmentId)
            return false;

    int maxId = 0;
    for (int i = 0; i < prescriptions.size(); i++)
        if (prescriptions.get(i)->getPrescriptionId() > maxId)
            maxId = prescriptions.get(i)->getPrescriptionId();

    char today[15]; getTodayDate(today);
    Prescription* pre = new Prescription(
        maxId + 1, appointmentId, apt->getPatientId(),
        doctorId, today, medicines, notes);
    prescriptions.add(pre);
    FileHandler::savePrescriptions(prescriptions);
    return true;
}

bool HospitalSystem::addDoctor(const char* name, const char* spec,
    const char* contact, const char* password,
    float fee)
{
    int maxId = 0;
    for (int i = 0; i < doctors.size(); i++)
        if (doctors.get(i)->getId() > maxId)
            maxId = doctors.get(i)->getId();
    doctors.add(new Doctor(maxId + 1, name, spec, contact, password, fee));
    FileHandler::saveDoctors(doctors);
    return true;
}

bool HospitalSystem::removeDoctor(int doctorId)
{
    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment* a = appointments.get(i);
        if (a->getDoctorId() == doctorId &&
            Validator::strEqual(a->getStatus(), "pending"))
            return false;
    }
    doctors.removeById(doctorId);
    FileHandler::saveDoctors(doctors);
    return true;
}

bool HospitalSystem::dischargePatient(int patientId)
{
    for (int i = 0; i < bills.size(); i++)
    {
        Bill* b = bills.get(i);
        if (b->getPatientId() == patientId &&
            Validator::strEqual(b->getStatus(), "unpaid"))
            return false;
    }
    for (int i = 0; i < appointments.size(); i++)
    {
        Appointment* a = appointments.get(i);
        if (a->getPatientId() == patientId &&
            Validator::strEqual(a->getStatus(), "pending"))
            return false;
    }
    FileHandler::dischargePatient(patientId, patients,
        appointments, bills, prescriptions);
    return true;
}

Storage<Patient>& HospitalSystem::getPatients() { return patients; }
Storage<Doctor>& HospitalSystem::getDoctors() { return doctors; }
Storage<Appointment>& HospitalSystem::getAppointments() { return appointments; }
Storage<Bill>& HospitalSystem::getBills() { return bills; }
Storage<Prescription>& HospitalSystem::getPrescriptions() { return prescriptions; }
Admin& HospitalSystem::getAdmin() { return admin; }

void HospitalSystem::logSecurity(const char* role,
    const char* enteredId,
    const char* result)
{
    FileHandler::logSecurityEvent(role, enteredId, result);
}