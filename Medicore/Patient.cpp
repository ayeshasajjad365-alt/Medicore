#include "Patient.h"
#include "Validator.h"

Patient::Patient()
{
    age = 0;
    gender[0] = '\0';
    contact[0] = '\0';
    balance = 0.0f;
}

Patient::Patient(int id, const char* name, int age, const char* gender,
    const char* contact, const char* password, float balance)
    : Person(id, name, password)
{
    this->age = age;
    this->balance = balance;

    int i = 0;
    while (gender[i] != '\0' && i < 4)
    {
        this->gender[i] = gender[i]; i++;
    }
    this->gender[i] = '\0';

    i = 0;
    while (contact[i] != '\0' && i < 14)
    {
        this->contact[i] = contact[i]; i++;
    }
    this->contact[i] = '\0';
}

int         Patient::getAge()     const { return age; }
const char* Patient::getGender()  const { return gender; }
const char* Patient::getContact() const { return contact; }
float       Patient::getBalance() const { return balance; }

void Patient::setBalance(float b) { balance = b; }
void Patient::setAge(int a) { age = a; }

void Patient::setContact(const char* c)
{
    int i = 0;
    while (c[i] != '\0' && i < 14) { contact[i] = c[i]; i++; }
    contact[i] = '\0';
}

void Patient::setGender(const char* g)
{
    int i = 0;
    while (g[i] != '\0' && i < 4) { gender[i] = g[i]; i++; }
    gender[i] = '\0';
}

Patient& Patient::operator+=(float amount)
{
    balance += amount;
    return *this;
}

Patient& Patient::operator-=(float amount)
{
    if (balance < amount)
        throw InsufficientFundsException("Insufficient funds in your account.");
    balance -= amount;
    return *this;
}

bool Patient::operator==(const Patient& other) const
{
    return id == other.id;
}

void        Patient::displayInfo() const {}
const char* Patient::getRole()     const { return "Patient"; }