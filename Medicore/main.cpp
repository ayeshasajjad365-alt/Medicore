//#include <SFML/Graphics.hpp>
//#include "HospitalSystem.h"
//#include "LoginScreen.h"
//#include "PatientScreen.h"
//#include "DoctorScreen.h"
//#include "AdminScreen.h"
//
//int main()
//{
//    HospitalSystem system;
//    system.loadAllData();
//
//    sf::RenderWindow window(
//        sf::VideoMode({ 1000,700 }),
//        "MediCore Hospital Management System"
//    );
//    window.setFramerateLimit(60);
//
//    LoginScreen   loginScreen;
//    PatientScreen patientScreen;
//    DoctorScreen  doctorScreen;
//    AdminScreen   adminScreen;
//
//    loginScreen.loadFont();
//    patientScreen.loadFont();
//    doctorScreen.loadFont();
//    adminScreen.loadFont();
//
//    AppScreen current = AppScreen::Login;
//
//    while (window.isOpen())
//    {
//        switch (current)
//        {
//        case AppScreen::Login:
//            loginScreen.setup();
//            current = loginScreen.run(window, system);
//            break;
//        case AppScreen::Patient:
//            current = patientScreen.run(window, system);
//            break;
//        case AppScreen::Doctor:
//            current = doctorScreen.run(window, system);
//            break;
//        case AppScreen::Admin:
//            adminScreen.setup();
//            current = adminScreen.run(window, system);
//            break;
//        case AppScreen::Exit:
//            window.close();
//            break;
//        }
//    }
//    return 0;
//}



#include <SFML/Graphics.hpp>
#include "HospitalSystem.h"
#include "LoginScreen.h"
#include "PatientScreen.h"
#include "DoctorScreen.h"
#include "AdminScreen.h"

// Forward declarations
HospitalSystem  initSystem();
sf::RenderWindow initWindow();
void            runApp(sf::RenderWindow& window, HospitalSystem& system,
    LoginScreen& ls, PatientScreen& ps,
    DoctorScreen& ds, AdminScreen& as);
void            loadScreenFonts(LoginScreen& ls, PatientScreen& ps,
    DoctorScreen& ds, AdminScreen& as);

// ============================================================
// Initialize system and load all data
// ============================================================
HospitalSystem initSystem()
{
    HospitalSystem system;
    system.loadAllData();
    return system;
}

// ============================================================
// Create SFML window
// ============================================================
sf::RenderWindow initWindow()
{
    return sf::RenderWindow(
        sf::VideoMode({ 1000,700 }),
        "MediCore Hospital Management System"
    );
}

// ============================================================
// Load fonts for all screens
// ============================================================
void loadScreenFonts(LoginScreen& ls, PatientScreen& ps,
    DoctorScreen& ds, AdminScreen& as)
{
    ls.loadFont();
    ps.loadFont();
    ds.loadFont();
    as.loadFont();
}

// ============================================================
// Main application loop
// ============================================================
void runApp(sf::RenderWindow& window, HospitalSystem& system,
    LoginScreen& ls, PatientScreen& ps,
    DoctorScreen& ds, AdminScreen& as)
{
    AppScreen current = AppScreen::Login;

    while (window.isOpen())
    {
        switch (current)
        {
        case AppScreen::Login:
            ls.setup();
            current = ls.run(window, system);
            break;
        case AppScreen::Patient:
            current = ps.run(window, system);
            break;
        case AppScreen::Doctor:
            current = ds.run(window, system);
            break;
        case AppScreen::Admin:
            as.setup();
            current = as.run(window, system);
            break;
        case AppScreen::Exit:
            window.close();
            break;
        }
    }
}

// ============================================================
// main — sequence of function calls only
// ============================================================
int main()
{
    HospitalSystem system = initSystem();
    sf::RenderWindow window = initWindow();
    window.setFramerateLimit(60);

    LoginScreen   loginScreen;
    PatientScreen patientScreen;
    DoctorScreen  doctorScreen;
    AdminScreen   adminScreen;

    loadScreenFonts(loginScreen, patientScreen, doctorScreen, adminScreen);
    runApp(window, system, loginScreen, patientScreen, doctorScreen, adminScreen);

    return 0;
}