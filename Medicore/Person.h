#pragma once

class Person
{
protected:
    int  id;
    char name[50];
    char password[30];

public:
    Person();
    Person(int id, const char* name, const char* password);

    int         getId()      const;
    const char* getName()    const;
    const char* getPassword()const;

    void setId(int id);
    void setName(const char* n);
    void setPassword(const char* p);

    virtual void        displayInfo() const = 0;
    virtual const char* getRole()     const = 0;

    virtual ~Person() {}
};