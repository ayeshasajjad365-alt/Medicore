#include "Person.h"

Person::Person()
{
    id = 0;
    name[0] = '\0';
    password[0] = '\0';
}

Person::Person(int id, const char* name, const char* password)
{
    this->id = id;
    int i = 0;
    while (name[i] != '\0' && i < 49)
    {
        this->name[i] = name[i]; i++;
    }
    this->name[i] = '\0';

    i = 0;
    while (password[i] != '\0' && i < 29)
    {
        this->password[i] = password[i]; i++;
    }
    this->password[i] = '\0';
}

int         Person::getId()       const { return id; }
const char* Person::getName()     const { return name; }
const char* Person::getPassword() const { return password; }

void Person::setId(int id) { this->id = id; }

void Person::setName(const char* n)
{
    int i = 0;
    while (n[i] != '\0' && i < 49) { name[i] = n[i]; i++; }
    name[i] = '\0';
}

void Person::setPassword(const char* p)
{
    int i = 0;
    while (p[i] != '\0' && i < 29) { password[i] = p[i]; i++; }
    password[i] = '\0';
}