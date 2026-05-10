#pragma once
#include "Person.h"

class Doctor : public Person
{
private:
    char  specialization[50];
    char  contact[15];
    float fee;

public:
    Doctor();
    Doctor(int id, const char* name, const char* specialization,
        const char* contact, const char* password, float fee);

    const char* getSpecialization() const;
    const char* getContact()        const;
    float       getFee()            const;

    void setFee(float f);
    void setSpecialization(const char* s);
    void setContact(const char* c);

    bool operator==(const Doctor& other) const;

    void        displayInfo() const override;
    const char* getRole()     const override;
};