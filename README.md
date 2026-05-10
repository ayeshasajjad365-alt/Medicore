![alt text](image.png)# MediCore Hospital Management System

A Hospital Management System built in **C++ with SFML 3** for the GUI, developed as part of the Object Oriented Programming course (Spring 2026, BCS-2B).

---

## GitHub Repository
https://github.com/ayeshasajjad365-alt/Medicore


---

## Project Overview

MediCore is a fully functional hospital management system that supports three user roles:

- **Patient** — Book/cancel appointments, view bills, pay bills, view prescriptions, top up balance
- **Doctor** — View today's appointments, mark complete/no-show, write prescriptions, view patient history
- **Admin** — Add/remove doctors and patients, view all records, discharge patients, view security log, generate daily report

All data is persisted in `.txt` files and restored on every startup. No data is hardcoded.

---

## Technologies Used

- **Language:** C++ (C++17)
- **GUI Library:** SFML 3.x
- **IDE:** Visual Studio 2022
- **Platform:** Windows (x64)

---

## How to Compile and Run

### Prerequisites

- Visual Studio 2022 (or later)
- SFML 3.x installed and linked to the project
- Windows OS (x64)

### Steps

1. Clone or download the repository:
   ```
   git clone https://github.com/YOUR_USERNAME/Medicore.git
   ```

2. Open `Medicore.sln` in Visual Studio

3. Make sure SFML 3.x is properly linked:
   - Go to **Project → Properties → VC++ Directories**
   - Add SFML include and lib paths
   - Under **Linker → Input**, add the required SFML `.lib` files

4. Place `font.ttf` in the same folder as the executable (`x64/Debug/`)

5. Place all `.txt` data files in the same folder as the executable:
   - `patients.txt`
   - `doctors.txt`
   - `admin.txt`
   - `appointments.txt`
   - `bills.txt`
   - `prescriptions.txt`
   - `security_log.txt`
   - `discharged.txt`

6. Press **F5** or click **Run** to build and launch

---

## Default Login Credentials

### Admin
| Field | Value |
|-------|-------|
| Role | Admin |
| ID | 1 |
| Password | admin123 |

### Sample Patient
| Field | Value |
|-------|-------|
| Role | Patient |
| ID | 1 |
| Password | pass123 |

### Sample Doctor
| Field | Value |
|-------|-------|
| Role | Doctor |
| ID | 1 |
| Password | doc456 |

> New patients and doctors can be added through the Admin panel.

---

## File Formats

All data files use comma-separated values (CSV), one record per line, no spaces around commas.

**patients.txt**
```
patient_id,name,age,gender,contact,password,balance
1,Ahmed Ali,28,M,03001234567,pass123,5000.00
```

**doctors.txt**
```
doctor_id,name,specialization,contact,password,fee
1,Dr. Sara Khan,Cardiology,03111234567,doc456,1500.00
```

**admin.txt**
```
admin_id,name,password
1,Admin,admin123
```

**appointments.txt**
```
appointment_id,patient_id,doctor_id,date,time_slot,status
1,1,1,15-04-2025,09:00,completed
```

**bills.txt**
```
bill_id,patient_id,appointment_id,amount,status,date
1,1,1,1500.00,paid,15-04-2025
```

**prescriptions.txt**
```
prescription_id,appointment_id,patient_id,doctor_id,date,medicines,notes
1,1,1,1,15-04-2025,Paracetamol 500mg;Amoxicillin 250mg,Take after meals
```

**security_log.txt**
```
timestamp,role,entered_id,result
15-04-2025 09:32:11,Patient,99,FAILED
```

---

## Project Structure

```
Medicore/
│
├── Person.h / Person.cpp           # Abstract base class
├── Patient.h / Patient.cpp         # Patient class (inherits Person)
├── Doctor.h / Doctor.cpp           # Doctor class (inherits Person)
├── Admin.h / Admin.cpp             # Admin class (inherits Person)
├── Appointment.h / Appointment.cpp # Appointment class
├── Bill.h / Bill.cpp               # Bill class
├── Prescription.h / Prescription.cpp  # Prescription class
├── Storage.h                       # Generic template storage class
├── FileHandler.h / FileHandler.cpp # All file I/O operations
├── Validator.h / Validator.cpp     # All input validation logic
├── Exceptions.h / Exceptions.cpp   # Custom exception classes
├── HospitalSystem.h / HospitalSystem.cpp  # Core business logic
├── AppScreen.h                     # Enum for screen states
├── GUI.h / GUI.cpp                 # Shared GUI components
├── LoginScreen.h / LoginScreen.cpp # Login screen
├── PatientScreen.h / PatientScreen.cpp    # Patient dashboard
├── DoctorScreen.h / DoctorScreen.cpp      # Doctor dashboard
├── AdminScreen.h / AdminScreen.cpp        # Admin dashboard
├── main.cpp                        # Entry point
│
├── patients.txt
├── doctors.txt
├── admin.txt
├── appointments.txt
├── bills.txt
├── prescriptions.txt
├── security_log.txt
├── discharged.txt
└── font.ttf
```

---

## OOP Concepts Used

| Concept | Where Used |
|---------|-----------|
| Inheritance | Patient, Doctor, Admin inherit from Person |
| Polymorphism | Virtual functions in Person overridden in derived classes |
| Encapsulation | All class fields are private, accessed via getters/setters |
| Abstraction | Person is abstract with pure virtual methods |
| Templates | Storage\<T\> is a generic template class |
| Operator Overloading | +=, -=, ==, << overloaded in Patient, Doctor, Appointment |
| Exception Handling | Custom exceptions for invalid input, insufficient funds, slot conflicts |
| File I/O | All data persisted in .txt files via FileHandler |
| Dynamic Memory | All arrays allocated with new, freed in destructors |

---

## Operator Overloads

| Operator | Class | Purpose |
|----------|-------|---------|
| `+=` | Patient | Add amount to balance |
| `-=` | Patient | Deduct amount from balance |
| `==` | Patient | Compare two patients by ID |
| `==` | Doctor | Compare two doctors by ID |
| `==` | Appointment | Detect scheduling conflict |
| `<<` | Patient | Formatted console output |
| `<<` | Doctor | Formatted console output |
| `<<` | Appointment | Formatted console output |

---

## Security

- After **3 consecutive failed login attempts**, the session is locked
- A message is displayed: `Account locked. Contact admin.`
- The failed attempt is logged to `security_log.txt` with timestamp, role, and entered ID

---

## Constraints Followed

- No `std::string` used anywhere
- No `std::vector` used anywhere
- No global variables
- No static arrays (dynamic allocation only)
- No `strcmp`, `strtok`, or built-in string functions
- All data read from and written to `.txt` files
- Each class declared in its own `.h` and defined in its own `.cpp`

---

## Author

**Name:** Ayesha Sajjad
**Roll Number:** 25l-0779 
**Section:** BCS-2B 
**Course:** Object Oriented Programming (Spring 2026)  
**Institution:** National University of Computer and Emerging Sciences (NUCES)
