#pragma once
#include "AppScreen.h"
#include "GUI.h"

class DoctorScreen
{
private:
    sf::Font           font;
    sf::RectangleShape topBar;
    sf::RectangleShape sidebar;
    char               welcomeStr[100];

    Button todayAptBtn, completeBtn, noShowBtn;
    Button prescribeBtn, patHistBtn, logoutBtn;
    Button actionBtn;

    TextInputBox input1, input2, input3;
    MessageBox   msgBox;

public:
    DoctorScreen() { welcomeStr[0] = '\0'; }

    bool loadFont() { return font.openFromFile("font.ttf"); }

    void setup(const char* doctorName, const char* spec)
    {
        topBar.setSize({ 1000,60 });
        topBar.setPosition({ 0,0 });
      topBar.setFillColor(Colors::Panel);
       
        sidebar.setSize({ 200,640 });
        sidebar.setPosition({ 0,60 });
        sidebar.setFillColor(Colors::Panel);

        welcomeStr[0] = '\0';
        Validator::appendStr(welcomeStr, "Dr. ");
        Validator::appendStr(welcomeStr, doctorName);
        Validator::appendStr(welcomeStr, " | ");
        Validator::appendStr(welcomeStr, spec);

        todayAptBtn.setup(font, "Today Appointments", 10, 80, 180, 44, Colors::InputBg, Colors::Accent, 11);
        completeBtn.setup(font, "Mark Complete", 10, 134, 180, 44, Colors::InputBg, Colors::Accent, 12);
        noShowBtn.setup(font, "Mark No-Show", 10, 188, 180, 44, Colors::InputBg, Colors::Accent, 12);
        prescribeBtn.setup(font, "Write Prescription", 10, 242, 180, 44, Colors::InputBg, Colors::Accent, 11);
        patHistBtn.setup(font, "Patient History", 10, 296, 180, 44, Colors::InputBg, Colors::Accent, 12);
        logoutBtn.setup(font, "Logout", 10, 620, 180, 44, Colors::DangerBtn, Colors::Danger, 14);
        actionBtn.setup(font, "Submit", 230, 340, 200, 44, Colors::Accent, Colors::AccentHover);

        input1.setup(font, "Enter value...", 230, 160, 550, 44);
        input2.setup(font, "Enter medicines...", 230, 220, 600, 44);
        input3.setup(font, "Enter notes...", 230, 280, 600, 44);

        msgBox.setup(font);
    }


   
    void drawBase(sf::RenderWindow& window, const char* title)
    {
        window.draw(topBar);
        window.draw(sidebar);
        sf::Text t1(font, "MediCore HMS", 22);
        t1.setFillColor(Colors::Accent);
        t1.setPosition({ 20,17 }); window.draw(t1);
        sf::Text t2(font, welcomeStr, 14);
        t2.setFillColor(Colors::TextSecondary);
        t2.setPosition({ 250,20 }); window.draw(t2);
        sf::Text t3(font, title, 20);
        t3.setFillColor(Colors::TextPrimary);
        t3.setPosition({ 230,75 }); window.draw(t3);
        todayAptBtn.draw(window); completeBtn.draw(window);
        noShowBtn.draw(window); prescribeBtn.draw(window);
        patHistBtn.draw(window); logoutBtn.draw(window);
    }

    void handleSidebar(const sf::Event& ev, sf::RenderWindow& w)
    {
        todayAptBtn.handleEvent(ev, w); completeBtn.handleEvent(ev, w);
        noShowBtn.handleEvent(ev, w); prescribeBtn.handleEvent(ev, w);
        patHistBtn.handleEvent(ev, w); logoutBtn.handleEvent(ev, w);
    }

    void runTodayPanel(sf::RenderWindow& window,
        HospitalSystem& system, int doctorId)
    {
        char today[15];
        system.getTodayDate(today);
        char listLines[25][200];
        int lc = 0;
        Validator::strCopy(listLines[lc++], "ID | Patient | Slot | Status", 200);
        Validator::strCopy(listLines[lc++], "-----------------------------------", 200);
        for (int i = 0; i < system.getAppointments().size(); i++)
        {
            Appointment* a = system.getAppointments().get(i);
            if (a->getDoctorId() != doctorId) continue;
            if (!Validator::strEqual(a->getDate(), today)) continue;
            char line[200]; line[0] = '\0';
            Validator::appendInt(line, a->getAppointmentId());
            Validator::appendStr(line, " | ");
            Validator::appendStr(line, a->getPatientName());
            Validator::appendStr(line, " | ");
            Validator::appendStr(line, a->getTimeSlot());
            Validator::appendStr(line, " | ");
            Validator::appendStr(line, a->getStatus());
            Validator::strCopy(listLines[lc++], line, 200);
            if (lc >= 23) break;
        }
        if (lc <= 2) Validator::strCopy(listLines[lc++], "No appointments today.", 200);

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                handleSidebar(*ev, window);
                if (completeBtn.isClicked(*ev, window)) { runMarkPanel(window, system, doctorId, true); return; }
                if (noShowBtn.isClicked(*ev, window)) { runMarkPanel(window, system, doctorId, false); return; }
                if (prescribeBtn.isClicked(*ev, window)) { runPrescribePanel(window, system, doctorId); return; }
                if (patHistBtn.isClicked(*ev, window)) { runPatHistPanel(window, system, doctorId); return; }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
            }
            window.clear(Colors::Background);
            drawBase(window, "Today's Appointments");
            for (int i = 0; i < lc; i++)
            {
                sf::Text line(font, listLines[i], 13);
                line.setFillColor(i < 2 ? Colors::Accent : Colors::TextPrimary);
                line.setPosition({ 230,(float)(95 + i * 22) });
                window.draw(line);
            }
            window.display();
        }
    }

    void runMarkPanel(sf::RenderWindow& window,
        HospitalSystem& system,
        int doctorId, bool isComplete)
    {
        input1.setup(font, "Appointment ID", 230, 160, 300, 44);
        if (isComplete)
            actionBtn.setup(font, "Mark Complete", 230, 220, 200, 44, Colors::SuccessBtn, Colors::Success);
        else
            actionBtn.setup(font, "Mark No-Show", 230, 220, 200, 44, Colors::DangerBtn, Colors::Danger);

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                if (msgBox.isVisible()) { msgBox.handleEvent(*ev, window); continue; }
                handleSidebar(*ev, window);
                input1.handleEvent(*ev, window);
                actionBtn.handleEvent(*ev, window);
                if (todayAptBtn.isClicked(*ev, window)) { runTodayPanel(window, system, doctorId); return; }
                if (prescribeBtn.isClicked(*ev, window)) { runPrescribePanel(window, system, doctorId); return; }
                if (patHistBtn.isClicked(*ev, window)) { runPatHistPanel(window, system, doctorId); return; }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
                if (actionBtn.isClicked(*ev, window))
                {
                    int aptId = Validator::strToInt(input1.getText());
                    bool ok = isComplete ? system.markComplete(doctorId, aptId) : system.markNoShow(doctorId, aptId);
                    if (ok) { msgBox.show(isComplete ? "Marked as completed." : "Marked as no-show."); input1.clear(); return; }
                    else msgBox.show("Invalid appointment ID.");
                }
            }
            window.clear(Colors::Background);
            drawBase(window, isComplete ? "Mark Complete" : "Mark No-Show");
            sf::Text l(font, "Appointment ID:", 14);
            l.setFillColor(Colors::TextSecondary);
            l.setPosition({ 230,140 }); window.draw(l);
            input1.draw(window); actionBtn.draw(window); msgBox.draw(window);
            window.display();
        }
    }

    void runPrescribePanel(sf::RenderWindow& window,
        HospitalSystem& system, int doctorId)
    {
        input1.setup(font, "Appointment ID", 230, 130, 300, 44);
        input2.setup(font, "Medicines (e.g. Paracetamol 500mg;Amoxicillin)", 230, 210, 600, 44);
        input3.setup(font, "Notes", 230, 290, 600, 44);
        actionBtn.setup(font, "Save Prescription", 230, 350, 220, 44, Colors::Accent, Colors::AccentHover);

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                if (msgBox.isVisible()) { msgBox.handleEvent(*ev, window); continue; }
                handleSidebar(*ev, window);
                input1.handleEvent(*ev, window); input2.handleEvent(*ev, window); input3.handleEvent(*ev, window);
                actionBtn.handleEvent(*ev, window);
                if (todayAptBtn.isClicked(*ev, window)) { runTodayPanel(window, system, doctorId); return; }
                if (completeBtn.isClicked(*ev, window)) { runMarkPanel(window, system, doctorId, true); return; }
                if (noShowBtn.isClicked(*ev, window)) { runMarkPanel(window, system, doctorId, false); return; }
                if (patHistBtn.isClicked(*ev, window)) { runPatHistPanel(window, system, doctorId); return; }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
                if (actionBtn.isClicked(*ev, window))
                {
                    int aptId = Validator::strToInt(input1.getText());
                    bool ok = system.writePrescription(doctorId, aptId, input2.getText(), input3.getText());
                    if (ok) { msgBox.show("Prescription saved!"); input1.clear(); input2.clear(); input3.clear(); return; }
                    else msgBox.show("Invalid appointment or already exists.");
                }
            }
            window.clear(Colors::Background);
            drawBase(window, "Write Prescription");
            sf::Text l1(font, "Appointment ID:", 14); l1.setFillColor(Colors::TextSecondary); l1.setPosition({ 230,110 }); window.draw(l1);
            sf::Text l2(font, "Medicines:", 14); l2.setFillColor(Colors::TextSecondary); l2.setPosition({ 230,190 }); window.draw(l2);
            sf::Text l3(font, "Notes:", 14); l3.setFillColor(Colors::TextSecondary); l3.setPosition({ 230,270 }); window.draw(l3);
            input1.draw(window); input2.draw(window); input3.draw(window);
            actionBtn.draw(window); msgBox.draw(window);
            window.display();
        }
    }

    void runPatHistPanel(sf::RenderWindow& window,
        HospitalSystem& system, int doctorId)
    {
        input1.setup(font, "Patient ID", 230, 130, 300, 44);
        actionBtn.setup(font, "View History", 230, 190, 200, 44, Colors::Accent, Colors::AccentHover);
        char listLines[20][200];
        int lc = 0;
        bool searched = false;

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                if (msgBox.isVisible()) { msgBox.handleEvent(*ev, window); continue; }
                handleSidebar(*ev, window);
                input1.handleEvent(*ev, window);
                actionBtn.handleEvent(*ev, window);
                if (todayAptBtn.isClicked(*ev, window)) { runTodayPanel(window, system, doctorId); return; }
                if (completeBtn.isClicked(*ev, window)) { runMarkPanel(window, system, doctorId, true); return; }
                if (noShowBtn.isClicked(*ev, window)) { runMarkPanel(window, system, doctorId, false); return; }
                if (prescribeBtn.isClicked(*ev, window)) { runPrescribePanel(window, system, doctorId); return; }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
                if (actionBtn.isClicked(*ev, window))
                {
                    int patId = Validator::strToInt(input1.getText());
                    lc = 0; searched = true;
                    bool access = false;
                    for (int i = 0; i < system.getAppointments().size(); i++)
                    {
                        Appointment* a = system.getAppointments().get(i);
                        if (a->getDoctorId() == doctorId && a->getPatientId() == patId &&
                            Validator::strEqual(a->getStatus(), "completed"))
                        {
                            access = true; break;
                        }
                    }
                    if (!access) { msgBox.show("Access denied. Not your patient."); searched = false; continue; }
                    Validator::strCopy(listLines[lc++], "Date | Medicines | Notes", 200);
                    Validator::strCopy(listLines[lc++], "-----------------------------------", 200);
                    for (int i = 0; i < system.getPrescriptions().size(); i++)
                    {
                        Prescription* p = system.getPrescriptions().get(i);
                        if (p->getPatientId() != patId || p->getDoctorId() != doctorId) continue;
                        char line[200]; line[0] = '\0';
                        Validator::appendStr(line, p->getDate());
                        Validator::appendStr(line, " | ");
                        Validator::appendStr(line, p->getMedicines());
                        Validator::appendStr(line, " | ");
                        Validator::appendStr(line, p->getNotes());
                        Validator::strCopy(listLines[lc++], line, 200);
                        if (lc >= 18) break;
                    }
                    if (lc <= 2) Validator::strCopy(listLines[lc++], "No records found.", 200);
                }
            }
            window.clear(Colors::Background);
            drawBase(window, "Patient History");
            sf::Text l(font, "Patient ID:", 14);
            l.setFillColor(Colors::TextSecondary);
            l.setPosition({ 230,110 }); window.draw(l);
            input1.draw(window); actionBtn.draw(window);
            if (searched)
                for (int i = 0; i < lc; i++)
                {
                    sf::Text line(font, listLines[i], 13);
                    line.setFillColor(i < 2 ? Colors::Accent : Colors::TextPrimary);
                    line.setPosition({ 230,(float)(260 + i * 22) });
                    window.draw(line);
                }
            msgBox.draw(window);
            window.display();
        }
    }

    AppScreen run(sf::RenderWindow& window, HospitalSystem& system)
    {
        Doctor* d = system.getLoggedInDoctor();
        if (!d) return AppScreen::Login;
        setup(d->getName(), d->getSpecialization());

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return AppScreen::Exit; }
                handleSidebar(*ev, window);
                if (todayAptBtn.isClicked(*ev, window)) { runTodayPanel(window, system, d->getId()); }
                if (completeBtn.isClicked(*ev, window)) { runMarkPanel(window, system, d->getId(), true); }
                if (noShowBtn.isClicked(*ev, window)) { runMarkPanel(window, system, d->getId(), false); }
                if (prescribeBtn.isClicked(*ev, window)) { runPrescribePanel(window, system, d->getId()); }
                if (patHistBtn.isClicked(*ev, window)) { runPatHistPanel(window, system, d->getId()); }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return AppScreen::Login; }
            }
            window.clear(Colors::Background);
            drawBase(window, "Doctor Dashboard");
            sf::Text msg(font, "Select an option from the sidebar.", 16);
            msg.setFillColor(Colors::TextSecondary);
            msg.setPosition({ 350,350 }); window.draw(msg);
            window.display();
        }
        return AppScreen::Exit;
    }
};