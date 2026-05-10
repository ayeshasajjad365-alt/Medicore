#pragma warning(disable: 4996)
#include "FileHandler.h"

static void stripNewline(char* s)
{
    int len = Validator::strLen(s);
    if (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) s[len - 1] = '\0';
    len = Validator::strLen(s);
    if (len > 0 && s[len - 1] == '\r') s[len - 1] = '\0';
}

static int splitCSV(char* line, char** tokens, int maxTokens)
{
    int count = 0;
    tokens[count++] = line;
    char* p = line;
    while (*p != '\0' && count < maxTokens)
    {
        if (*p == ',') { *p = '\0'; tokens[count++] = p + 1; }
        p++;
    }
    return count;
}

void FileHandler::loadPatients(Storage<Patient>& storage)
{
    FILE* f = fopen("patients.txt", "r");
    if (!f) return;
    char line[200];
    while (fgets(line, 200, f))
    {
        stripNewline(line);
        char* t[7]; int c = splitCSV(line, t, 7);
        if (c < 7) continue;
        storage.add(new Patient(
            Validator::strToInt(t[0]), t[1],
            Validator::strToInt(t[2]), t[3],
            t[4], t[5], Validator::strToFloat(t[6])));
    }
    fclose(f);
}

void FileHandler::loadDoctors(Storage<Doctor>& storage)
{
    FILE* f = fopen("doctors.txt", "r");
    if (!f) return;
    char line[200];
    while (fgets(line, 200, f))
    {
        stripNewline(line);
        char* t[6]; int c = splitCSV(line, t, 6);
        if (c < 6) continue;
        storage.add(new Doctor(
            Validator::strToInt(t[0]), t[1], t[2],
            t[3], t[4], Validator::strToFloat(t[5])));
    }
    fclose(f);
}

void FileHandler::loadAdmin(Admin& admin)
{
    FILE* f = fopen("admin.txt", "r");
    if (!f) return;
    char line[200];
    if (fgets(line, 200, f))
    {
        stripNewline(line);
        char* t[3]; int c = splitCSV(line, t, 3);
        if (c >= 3)
        {
            admin.setId(Validator::strToInt(t[0]));
            admin.setName(t[1]);
            admin.setPassword(t[2]);
        }
    }
    fclose(f);
}

void FileHandler::loadAppointments(Storage<Appointment>& storage)
{
    FILE* f = fopen("appointments.txt", "r");
    if (!f) return;
    char line[300];
    while (fgets(line, 300, f))
    {
        stripNewline(line);
        char* t[6]; int c = splitCSV(line, t, 6);
        if (c < 6) continue;
        storage.add(new Appointment(
            Validator::strToInt(t[0]),
            Validator::strToInt(t[1]),
            Validator::strToInt(t[2]),
            t[3], t[4], t[5], 0.0f));
    }
    fclose(f);
}

void FileHandler::loadBills(Storage<Bill>& storage)
{
    FILE* f = fopen("bills.txt", "r");
    if (!f) return;
    char line[200];
    while (fgets(line, 200, f))
    {
        stripNewline(line);
        char* t[6]; int c = splitCSV(line, t, 6);
        if (c < 6) continue;
        storage.add(new Bill(
            Validator::strToInt(t[0]),
            Validator::strToInt(t[1]),
            Validator::strToInt(t[2]),
            Validator::strToFloat(t[3]), t[4], t[5]));
    }
    fclose(f);
}

void FileHandler::loadPrescriptions(Storage<Prescription>& storage)
{
    FILE* f = fopen("prescriptions.txt", "r");
    if (!f) return;
    char line[1000];
    while (fgets(line, 1000, f))
    {
        stripNewline(line);
        char* t[7]; int c = splitCSV(line, t, 7);
        if (c < 7) continue;
        storage.add(new Prescription(
            Validator::strToInt(t[0]),
            Validator::strToInt(t[1]),
            Validator::strToInt(t[2]),
            Validator::strToInt(t[3]),
            t[4], t[5], t[6]));
    }
    fclose(f);
}

void FileHandler::savePatients(Storage<Patient>& storage)
{
    FILE* f = fopen("patients.txt", "w");
    if (!f) return;
    for (int i = 0; i < storage.size(); i++)
    {
        Patient* p = storage.get(i);
        char buf[300]; buf[0] = '\0';
        Validator::appendInt(buf, p->getId());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, p->getName());
        Validator::appendStr(buf, ",");
        Validator::appendInt(buf, p->getAge());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, p->getGender());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, p->getContact());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, p->getPassword());
        Validator::appendStr(buf, ",");
        char bal[20]; Validator::floatToStr(p->getBalance(), bal);
        Validator::appendStr(buf, bal);
        Validator::appendStr(buf, "\n");
        fputs(buf, f);
    }
    fclose(f);
}

void FileHandler::saveDoctors(Storage<Doctor>& storage)
{
    FILE* f = fopen("doctors.txt", "w");
    if (!f) return;
    for (int i = 0; i < storage.size(); i++)
    {
        Doctor* d = storage.get(i);
        char buf[300]; buf[0] = '\0';
        Validator::appendInt(buf, d->getId());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, d->getName());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, d->getSpecialization());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, d->getContact());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, d->getPassword());
        Validator::appendStr(buf, ",");
        char fee[20]; Validator::floatToStr(d->getFee(), fee);
        Validator::appendStr(buf, fee);
        Validator::appendStr(buf, "\n");
        fputs(buf, f);
    }
    fclose(f);
}

void FileHandler::saveAppointments(Storage<Appointment>& storage)
{
    FILE* f = fopen("appointments.txt", "w");
    if (!f) return;
    for (int i = 0; i < storage.size(); i++)
    {
        Appointment* a = storage.get(i);
        char buf[300]; buf[0] = '\0';
        Validator::appendInt(buf, a->getAppointmentId());
        Validator::appendStr(buf, ",");
        Validator::appendInt(buf, a->getPatientId());
        Validator::appendStr(buf, ",");
        Validator::appendInt(buf, a->getDoctorId());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, a->getDate());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, a->getTimeSlot());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, a->getStatus());
        Validator::appendStr(buf, "\n");
        fputs(buf, f);
    }
    fclose(f);
}

void FileHandler::saveBills(Storage<Bill>& storage)
{
    FILE* f = fopen("bills.txt", "w");
    if (!f) return;
    for (int i = 0; i < storage.size(); i++)
    {
        Bill* b = storage.get(i);
        char buf[300]; buf[0] = '\0';
        Validator::appendInt(buf, b->getBillId());
        Validator::appendStr(buf, ",");
        Validator::appendInt(buf, b->getPatientId());
        Validator::appendStr(buf, ",");
        Validator::appendInt(buf, b->getAppointmentId());
        Validator::appendStr(buf, ",");
        char amt[20]; Validator::floatToStr(b->getAmount(), amt);
        Validator::appendStr(buf, amt);
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, b->getStatus());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, b->getDate());
        Validator::appendStr(buf, "\n");
        fputs(buf, f);
    }
    fclose(f);
}

void FileHandler::savePrescriptions(Storage<Prescription>& storage)
{
    FILE* f = fopen("prescriptions.txt", "w");
    if (!f) return;
    for (int i = 0; i < storage.size(); i++)
    {
        Prescription* pr = storage.get(i);
        char buf[1000]; buf[0] = '\0';
        Validator::appendInt(buf, pr->getPrescriptionId());
        Validator::appendStr(buf, ",");
        Validator::appendInt(buf, pr->getAppointmentId());
        Validator::appendStr(buf, ",");
        Validator::appendInt(buf, pr->getPatientId());
        Validator::appendStr(buf, ",");
        Validator::appendInt(buf, pr->getDoctorId());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, pr->getDate());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, pr->getMedicines());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, pr->getNotes());
        Validator::appendStr(buf, "\n");
        fputs(buf, f);
    }
    fclose(f);
}

void FileHandler::logSecurityEvent(const char* role,
    const char* enteredId,
    const char* result)
{
    FILE* f = fopen("security_log.txt", "a");
    if (!f) return;
    time_t now = time(0);
    char timeBuf[30];
    struct tm* t = localtime(&now);
    strftime(timeBuf, 30, "%d-%m-%Y %H:%M:%S", t);
    char buf[300]; buf[0] = '\0';
    Validator::appendStr(buf, timeBuf);
    Validator::appendStr(buf, ",");
    Validator::appendStr(buf, role);
    Validator::appendStr(buf, ",");
    Validator::appendStr(buf, enteredId);
    Validator::appendStr(buf, ",");
    Validator::appendStr(buf, result);
    Validator::appendStr(buf, "\n");
    fputs(buf, f);
    fclose(f);
}

void FileHandler::dischargePatient(int patientId,
    Storage<Patient>& patients,
    Storage<Appointment>& appointments,
    Storage<Bill>& bills,
    Storage<Prescription>& prescriptions)
{
    Patient* p = nullptr;
    for (int i = 0; i < patients.size(); i++)
        if (patients.get(i)->getId() == patientId)
        {
            p = patients.get(i); break;
        }
    if (!p) return;

    FILE* f = fopen("discharged.txt", "a");
    if (f)
    {
        char buf[300]; buf[0] = '\0';
        Validator::appendInt(buf, p->getId());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, p->getName());
        Validator::appendStr(buf, ",");
        Validator::appendInt(buf, p->getAge());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, p->getGender());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, p->getContact());
        Validator::appendStr(buf, ",");
        Validator::appendStr(buf, p->getPassword());
        Validator::appendStr(buf, ",");
        char bal[20]; Validator::floatToStr(p->getBalance(), bal);
        Validator::appendStr(buf, bal);
        Validator::appendStr(buf, "\n");
        fputs(buf, f);
        fclose(f);
    }
   
    patients.removeById(patientId);
    for (int i = appointments.size() - 1; i >= 0; i--)
        if (appointments.get(i)->getPatientId() == patientId)
            appointments.removeAt(i);
    for (int i = bills.size() - 1; i >= 0; i--)
        if (bills.get(i)->getPatientId() == patientId)
            bills.removeAt(i);
    for (int i = prescriptions.size() - 1; i >= 0; i--)
        if (prescriptions.get(i)->getPatientId() == patientId)
            prescriptions.removeAt(i);

    savePatients(patients);
    saveAppointments(appointments);
    saveBills(bills);
    savePrescriptions(prescriptions);
}