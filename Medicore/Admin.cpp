#include "Admin.h"

Admin::Admin() : Person() {}

Admin::Admin(int id, const char* name, const char* password)
    : Person(id, name, password) {
}

void        Admin::displayInfo() const {}
const char* Admin::getRole()     const { return "Admin"; }