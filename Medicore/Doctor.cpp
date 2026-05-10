#include "Doctor.h"

Doctor::Doctor()
{
    specialization[0] = '\0';
    contact[0] = '\0';
    fee = 0.0f;
}

Doctor::Doctor(int id, const char* name, const char* specialization,
    const char* contact, const char* password, float fee)
    : Person(id, name, password)
{
    this->fee = fee;
    int i = 0;
    while (specialization[i] != '\0' && i < 49)
    {
        this->specialization[i] = specialization[i]; i++;
    }
    this->specialization[i] = '\0';

    i = 0;
    while (contact[i] != '\0' && i < 14)
    {
        this->contact[i] = contact[i]; i++;
    }
    this->contact[i] = '\0';
}

const char* Doctor::getSpecialization() const { return specialization; }
const char* Doctor::getContact()        const { return contact; }
float       Doctor::getFee()            const { return fee; }

void Doctor::setFee(float f) { fee = f; }

void Doctor::setSpecialization(const char* s)
{
    int i = 0;
    while (s[i] != '\0' && i < 49) { specialization[i] = s[i]; i++; }
    specialization[i] = '\0';
}

void Doctor::setContact(const char* c)
{
    int i = 0;
    while (c[i] != '\0' && i < 14) { contact[i] = c[i]; i++; }
    contact[i] = '\0';
}

bool Doctor::operator==(const Doctor& other) const
{
    return id == other.id;
}

void        Doctor::displayInfo() const {}
const char* Doctor::getRole()     const { return "Doctor"; }