#pragma once
#include "Person.h"
#include "Exceptions.h"

class Patient : public Person
{
private:
    int   age;
    char  gender[5];
    char  contact[15];
    float balance;

public:
    Patient();
    Patient(int id, const char* name, int age, const char* gender,
        const char* contact, const char* password, float balance);

    int         getAge()     const;
    const char* getGender()  const;
    const char* getContact() const;
    float       getBalance() const;

    void setBalance(float b);
    void setAge(int a);
    void setContact(const char* c);
    void setGender(const char* g);

    Patient& operator+=(float amount);
    Patient& operator-=(float amount);
    bool     operator==(const Patient& other) const;

    void        displayInfo() const override;
    const char* getRole()     const override;
};