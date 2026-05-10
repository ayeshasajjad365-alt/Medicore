#pragma once
#include "Person.h"

class Admin : public Person
{
public:
    Admin();
    Admin(int id, const char* name, const char* password);

    void        displayInfo() const override;
    const char* getRole()     const override;
};