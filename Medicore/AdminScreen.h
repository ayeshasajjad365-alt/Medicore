#pragma once
#include "AppScreen.h"
#include "GUI.h"

class AdminScreen
{
private:
    sf::Font           font;
    sf::RectangleShape topBar;
    sf::RectangleShape sidebar;

    Button addDoctorBtn, removeDoctorBtn, viewPatientsBtn;
    Button viewDoctorsBtn, viewApptsBtn, unpaidBillsBtn;
    Button dischargeBtn, securityBtn, reportBtn, logoutBtn;
    Button actionBtn;

    TextInputBox input1, input2, input3, input4, input5;
    MessageBox   msgBox;

public:
    AdminScreen() {}

    bool loadFont() { return font.openFromFile("font.ttf"); }

    void setup()
    {
        topBar.setSize({ 1000,60 });
        topBar.setPosition({ 0,0 });
        topBar.setFillColor(Colors::Panel);

        sidebar.setSize({ 200,640 });
        sidebar.setPosition({ 0,60 });
        sidebar.setFillColor(Colors::Panel);

        addDoctorBtn.setup(font, "Add Doctor", 10, 70, 180, 38, sf::Color(139, 92, 246), sf::Color(109, 40, 217), 12);
        removeDoctorBtn.setup(font, "Remove Doctor", 10, 113, 180, 38, sf::Color(244, 63, 94), sf::Color(220, 38, 38), 12);
        viewPatientsBtn.setup(font, "View Patients", 10, 156, 180, 38, sf::Color(59, 130, 246), sf::Color(37, 99, 235), 12);
        viewDoctorsBtn.setup(font, "View Doctors", 10, 199, 180, 38, sf::Color(249, 115, 22), sf::Color(234, 88, 12), 12);
        viewApptsBtn.setup(font, "All Appointments", 10, 242, 180, 38, sf::Color(236, 72, 153), sf::Color(219, 39, 119), 12);
        unpaidBillsBtn.setup(font, "Unpaid Bills", 10, 285, 180, 38, sf::Color(251, 191, 36), sf::Color(217, 119, 6), 12);
        dischargeBtn.setup(font, "Discharge Patient", 10, 328, 180, 38, sf::Color(20, 184, 166), sf::Color(13, 148, 136), 12);
        securityBtn.setup(font, "Security Log", 10, 371, 180, 38, sf::Color(167, 139, 250), sf::Color(139, 92, 246), 12);
        reportBtn.setup(font, "Daily Report", 10, 414, 180, 38, sf::Color(52, 211, 153), sf::Color(16, 185, 129), 12);
        logoutBtn.setup(font, "Logout", 10, 620, 180, 44, sf::Color(244, 63, 94), sf::Color(190, 18, 60), 14);
        
        actionBtn.setup(font, "Submit", 230, 395, 200, 42, Colors::Accent, Colors::AccentHover);

        input1.setup(font, "Name", 230, 130, 500, 40);
        input2.setup(font, "Specialization", 230, 182, 500, 40);
        input3.setup(font, "Contact", 230, 234, 500, 40);
        input4.setup(font, "Password", 230, 286, 500, 40, true);
        input5.setup(font, "Fee", 230, 338, 500, 40);

        msgBox.setup(font);
    }

    void drawBase(sf::RenderWindow& window, const char* title)
    {
        window.draw(topBar);
        window.draw(sidebar);
        sf::Text t1(font, "MediCore HMS", 22);
        t1.setFillColor(Colors::Accent);
        t1.setPosition({ 20,17 }); window.draw(t1);
        sf::Text t2(font, "Admin Panel", 15);
        t2.setFillColor(Colors::TextSecondary);
        t2.setPosition({ 450,20 }); window.draw(t2);
        sf::Text t3(font, title, 20);
        t3.setFillColor(Colors::TextPrimary);
        t3.setPosition({ 230,75 }); window.draw(t3);
        addDoctorBtn.draw(window); removeDoctorBtn.draw(window);
        viewPatientsBtn.draw(window); viewDoctorsBtn.draw(window);
        viewApptsBtn.draw(window); unpaidBillsBtn.draw(window);
        dischargeBtn.draw(window); securityBtn.draw(window);
        reportBtn.draw(window); logoutBtn.draw(window);
    }

    void handleSidebar(const sf::Event& ev, sf::RenderWindow& w)
    {
        addDoctorBtn.handleEvent(ev, w); removeDoctorBtn.handleEvent(ev, w);
        viewPatientsBtn.handleEvent(ev, w); viewDoctorsBtn.handleEvent(ev, w);
        viewApptsBtn.handleEvent(ev, w); unpaidBillsBtn.handleEvent(ev, w);
        dischargeBtn.handleEvent(ev, w); securityBtn.handleEvent(ev, w);
        reportBtn.handleEvent(ev, w); logoutBtn.handleEvent(ev, w);
    }

    void runAddDoctor(sf::RenderWindow& window, HospitalSystem& system)
    {
        input1.setup(font, "Name", 230, 130, 500, 40);
        input2.setup(font, "Specialization", 230, 182, 500, 40);
        input3.setup(font, "Contact (11 digits)", 230, 234, 500, 40);
        input4.setup(font, "Password (min 6)", 230, 286, 500, 40, true);
        input5.setup(font, "Fee (PKR)", 230, 338, 500, 40);
        actionBtn.setup(font, "Add Doctor", 230, 395, 200, 42, Colors::SuccessBtn, Colors::Success);

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                if (msgBox.isVisible()) { msgBox.handleEvent(*ev, window); continue; }
                handleSidebar(*ev, window);
                input1.handleEvent(*ev, window); input2.handleEvent(*ev, window);
                input3.handleEvent(*ev, window); input4.handleEvent(*ev, window);
                input5.handleEvent(*ev, window); actionBtn.handleEvent(*ev, window);
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
                if (actionBtn.isClicked(*ev, window))
                {
                    if (!Validator::isValidContact(input3.getText()))
                    {
                        msgBox.show("Contact must be 11 digits."); continue;
                    }
                    if (!Validator::isValidPassword(input4.getText()))
                    {
                        msgBox.show("Password min 6 characters."); continue;
                    }
                    if (!Validator::isPositiveFloat(input5.getText()))
                    {
                        msgBox.show("Fee must be positive number."); continue;
                    }
                    float fee = Validator::strToFloat(input5.getText());
                    system.addDoctor(input1.getText(), input2.getText(),
                        input3.getText(), input4.getText(), fee);
                    msgBox.show("Doctor added successfully!");
                    input1.clear(); input2.clear();
                    input3.clear(); input4.clear(); input5.clear();
                    return;
                }
            }
            window.clear(Colors::Background);
            drawBase(window, "Add Doctor");
            const char* labs[5] = { "Name:","Specialization:","Contact:","Password:","Fee:" };
            float labY[5] = { 112,164,216,268,320 };
            for (int i = 0; i < 5; i++)
            {
                sf::Text l(font, labs[i], 13);
                l.setFillColor(Colors::TextSecondary);
                l.setPosition({ 230,labY[i] }); window.draw(l);
            }
            input1.draw(window); input2.draw(window);
            input3.draw(window); input4.draw(window);
            input5.draw(window); actionBtn.draw(window);
            msgBox.draw(window);
            window.display();
        }
    }

    void runListPanel(sf::RenderWindow& window,
        HospitalSystem& system, int type)
    {
        char listLines[30][200];
        int lc = 0;

        if (type == 2)
        {
            Validator::strCopy(listLines[lc++], "ID | Name | Specialization | Fee", 200);
            Validator::strCopy(listLines[lc++], "-----------------------------------", 200);
            for (int i = 0; i < system.getDoctors().size(); i++)
            {
                Doctor* d = system.getDoctors().get(i);
                char line[200]; line[0] = '\0';
                Validator::appendInt(line, d->getId());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, d->getName());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, d->getSpecialization());
                Validator::appendStr(line, " | PKR ");
                char fee[20]; Validator::floatToStr(d->getFee(), fee);
                Validator::appendStr(line, fee);
                Validator::strCopy(listLines[lc++], line, 200);
                if (lc >= 15) break;
            }
        }
        else if (type == 3)
        {
            Validator::strCopy(listLines[lc++], "ID | Name | Age | Gender | Balance", 200);
            Validator::strCopy(listLines[lc++], "-----------------------------------", 200);
            for (int i = 0; i < system.getPatients().size(); i++)
            {
                Patient* p = system.getPatients().get(i);
                char line[200]; line[0] = '\0';
                Validator::appendInt(line, p->getId());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, p->getName());
                Validator::appendStr(line, " | ");
                Validator::appendInt(line, p->getAge());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, p->getGender());
                Validator::appendStr(line, " | PKR ");
                char bal[20]; Validator::floatToStr(p->getBalance(), bal);
                Validator::appendStr(line, bal);
                Validator::strCopy(listLines[lc++], line, 200);
                if (lc >= 25) break;
            }
        }
        else if (type == 4)
        {
            Validator::strCopy(listLines[lc++], "ID | Name | Specialization | Contact | Fee", 200);
            Validator::strCopy(listLines[lc++], "-----------------------------------", 200);
            for (int i = 0; i < system.getDoctors().size(); i++)
            {
                Doctor* d = system.getDoctors().get(i);
                char line[200]; line[0] = '\0';
                Validator::appendInt(line, d->getId());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, d->getName());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, d->getSpecialization());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, d->getContact());
                Validator::appendStr(line, " | PKR ");
                char fee[20]; Validator::floatToStr(d->getFee(), fee);
                Validator::appendStr(line, fee);
                Validator::strCopy(listLines[lc++], line, 200);
                if (lc >= 25) break;
            }
        }
        else if (type == 5)
        {
            Validator::strCopy(listLines[lc++], "ID | Patient | Doctor | Date | Slot | Status", 200);
            Validator::strCopy(listLines[lc++], "-----------------------------------", 200);
            for (int i = 0; i < system.getAppointments().size(); i++)
            {
                Appointment* a = system.getAppointments().get(i);
                char line[200]; line[0] = '\0';
                Validator::appendInt(line, a->getAppointmentId());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, a->getPatientName());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, a->getDoctorName());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, a->getDate());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, a->getTimeSlot());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, a->getStatus());
                Validator::strCopy(listLines[lc++], line, 200);
                if (lc >= 25) break;
            }
        }
        else if (type == 6)
        {
            Validator::strCopy(listLines[lc++], "BillID | Patient | Amount | Date", 200);
            Validator::strCopy(listLines[lc++], "-----------------------------------", 200);
            for (int i = 0; i < system.getBills().size(); i++)
            {
                Bill* b = system.getBills().get(i);
                if (!Validator::strEqual(b->getStatus(), "unpaid")) continue;
                char line[200]; line[0] = '\0';
                Validator::appendInt(line, b->getBillId());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, b->getPatientName());
                Validator::appendStr(line, " | PKR ");
                char amt[20]; Validator::floatToStr(b->getAmount(), amt);
                Validator::appendStr(line, amt);
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, b->getDate());
                Validator::strCopy(listLines[lc++], line, 200);
                if (lc >= 25) break;
            }
            if (lc <= 2) Validator::strCopy(listLines[lc++], "No unpaid bills.", 200);
        }

        input1.setup(font, "Enter ID", 230, 500, 300, 40);
        if (type == 2)
            actionBtn.setup(font, "Remove Doctor", 230, 550, 200, 40, Colors::DangerBtn, Colors::Danger);

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                if (msgBox.isVisible()) { msgBox.handleEvent(*ev, window); continue; }
                handleSidebar(*ev, window);
                if (type == 2)
                {
                    input1.handleEvent(*ev, window);
                    actionBtn.handleEvent(*ev, window);
                    if (actionBtn.isClicked(*ev, window))
                    {
                        int id = Validator::strToInt(input1.getText());
                        bool ok = system.removeDoctor(id);
                        if (ok) { msgBox.show("Doctor removed."); return; }
                        else msgBox.show("Cannot remove. Has pending appointments.");
                    }
                }
                if (addDoctorBtn.isClicked(*ev, window)) { runAddDoctor(window, system); return; }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
            }
            const char* titles[7] = { "","","Remove Doctor","View Patients","View Doctors","All Appointments","Unpaid Bills" };
            window.clear(Colors::Background);
            drawBase(window, titles[type]);
            for (int i = 0; i < lc; i++)
            {
                sf::Text line(font, listLines[i], 13);
                line.setFillColor(i < 2 ? Colors::Accent : Colors::TextPrimary);
                line.setPosition({ 230,(float)(95 + i * 22) });
                window.draw(line);
            }
            if (type == 2)
            {
                sf::Text l(font, "Doctor ID to remove:", 13);
                l.setFillColor(Colors::TextSecondary);
                l.setPosition({ 230,482 }); window.draw(l);
                input1.draw(window);
                actionBtn.draw(window);
            }
            msgBox.draw(window);
            window.display();
        }
    }

    void runDischarge(sf::RenderWindow& window, HospitalSystem& system)
    {
        input1.setup(font, "Patient ID", 230, 145, 300, 44);
        actionBtn.setup(font, "Discharge", 230, 210, 200, 44, Colors::DangerBtn, Colors::Danger);

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                if (msgBox.isVisible()) { msgBox.handleEvent(*ev, window); continue; }
                handleSidebar(*ev, window);
                input1.handleEvent(*ev, window);
                actionBtn.handleEvent(*ev, window);
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
                if (actionBtn.isClicked(*ev, window))
                {
                    int id = Validator::strToInt(input1.getText());
                    bool ok = system.dischargePatient(id);
                    if (ok) { msgBox.show("Patient discharged."); return; }
                    else msgBox.show("Cannot discharge. Unpaid bills or pending appointments.");
                }
            }
            window.clear(Colors::Background);
            drawBase(window, "Discharge Patient");
            sf::Text l(font, "Patient ID:", 14);
            l.setFillColor(Colors::TextSecondary);
            l.setPosition({ 230,125 }); window.draw(l);
            input1.draw(window); actionBtn.draw(window);
            msgBox.draw(window);
            window.display();
        }
    }

    void runSecurityLog(sf::RenderWindow& window, HospitalSystem& system)
    {
        char listLines[30][200];
        int lc = 0;
        FILE* f = fopen("security_log.txt", "r");
        if (!f) Validator::strCopy(listLines[lc++], "No security events logged.", 200);
        else
        {
            char line[200];
            while (fgets(line, 200, f) && lc < 28)
            {
                int len = Validator::strLen(line);
                if (len > 0 && line[len - 1] == '\n') line[len - 1] = '\0';
                Validator::strCopy(listLines[lc++], line, 200);
            }
            fclose(f);
            if (lc == 0) Validator::strCopy(listLines[lc++], "No security events logged.", 200);
        }

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                handleSidebar(*ev, window);
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
            }
            window.clear(Colors::Background);
            drawBase(window, "Security Log");
            for (int i = 0; i < lc; i++)
            {
                sf::Text line(font, listLines[i], 13);
                line.setFillColor(Colors::TextPrimary);
                line.setPosition({ 230,(float)(95 + i * 22) });
                window.draw(line);
            }
            window.display();
        }
    }

    void runDailyReport(sf::RenderWindow& window, HospitalSystem& system)
    {
        char today[15]; system.getTodayDate(today);
        int total = 0, pending = 0, completed = 0, noshow = 0, cancelled = 0;
        float revenue = 0;

        for (int i = 0; i < system.getAppointments().size(); i++)
        {
            Appointment* a = system.getAppointments().get(i);
            if (!Validator::strEqual(a->getDate(), today)) continue;
            total++;
            if (Validator::strEqual(a->getStatus(), "pending"))   pending++;
            if (Validator::strEqual(a->getStatus(), "completed")) completed++;
            if (Validator::strEqual(a->getStatus(), "noshow"))    noshow++;
            if (Validator::strEqual(a->getStatus(), "cancelled")) cancelled++;
        }
        for (int i = 0; i < system.getBills().size(); i++)
        {
            Bill* b = system.getBills().get(i);
            if (Validator::strEqual(b->getStatus(), "paid") &&
                Validator::strEqual(b->getDate(), today))
                revenue += b->getAmount();
        }

        char listLines[20][200];
        int lc = 0;
        char line[200];

        Validator::strCopy(listLines[lc++], "=== DAILY REPORT ===", 200);
        line[0] = '\0';
        Validator::appendStr(line, "Date: ");
        Validator::appendStr(line, today);
        Validator::strCopy(listLines[lc++], line, 200);

        line[0] = '\0';
        Validator::appendStr(line, "Appointments: Total=");
        Validator::appendInt(line, total);
        Validator::appendStr(line, " Pending=");
        Validator::appendInt(line, pending);
        Validator::appendStr(line, " Completed=");
        Validator::appendInt(line, completed);
        Validator::appendStr(line, " No-show=");
        Validator::appendInt(line, noshow);
        Validator::appendStr(line, " Cancelled=");
        Validator::appendInt(line, cancelled);
        Validator::strCopy(listLines[lc++], line, 200);

        line[0] = '\0';
        Validator::appendStr(line, "Revenue Today: PKR ");
        char rev[20]; Validator::floatToStr(revenue, rev);
        Validator::appendStr(line, rev);
        Validator::strCopy(listLines[lc++], line, 200);

        Validator::strCopy(listLines[lc++], "--- Patients with Unpaid Bills ---", 200);
        for (int i = 0; i < system.getPatients().size(); i++)
        {
            Patient* p = system.getPatients().get(i);
            float owed = 0;
            for (int j = 0; j < system.getBills().size(); j++)
            {
                Bill* b = system.getBills().get(j);
                if (b->getPatientId() == p->getId() &&
                    Validator::strEqual(b->getStatus(), "unpaid"))
                    owed += b->getAmount();
            }
            if (owed > 0)
            {
                line[0] = '\0';
                Validator::appendStr(line, p->getName());
                Validator::appendStr(line, " owes PKR ");
                char o[20]; Validator::floatToStr(owed, o);
                Validator::appendStr(line, o);
                Validator::strCopy(listLines[lc++], line, 200);
            }
            if (lc >= 18) break;
        }

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                handleSidebar(*ev, window);
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
            }
            window.clear(Colors::Background);
            drawBase(window, "Daily Report");
            for (int i = 0; i < lc; i++)
            {
                sf::Text line(font, listLines[i], 14);
                line.setFillColor(i == 0 ? Colors::Accent : Colors::TextPrimary);
                line.setPosition({ 230,(float)(95 + i * 26) });
                window.draw(line);
            }
            window.display();
        }
    }

    AppScreen run(sf::RenderWindow& window, HospitalSystem& system)
    {
        setup();
        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return AppScreen::Exit; }
                handleSidebar(*ev, window);
                if (addDoctorBtn.isClicked(*ev, window)) { runAddDoctor(window, system); }
                if (removeDoctorBtn.isClicked(*ev, window)) { runListPanel(window, system, 2); }
                if (viewPatientsBtn.isClicked(*ev, window)) { runListPanel(window, system, 3); }
                if (viewDoctorsBtn.isClicked(*ev, window)) { runListPanel(window, system, 4); }
                if (viewApptsBtn.isClicked(*ev, window)) { runListPanel(window, system, 5); }
                if (unpaidBillsBtn.isClicked(*ev, window)) { runListPanel(window, system, 6); }
                if (dischargeBtn.isClicked(*ev, window)) { runDischarge(window, system); }
                if (securityBtn.isClicked(*ev, window)) { runSecurityLog(window, system); }
                if (reportBtn.isClicked(*ev, window)) { runDailyReport(window, system); }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return AppScreen::Login; }
            }
            window.clear(Colors::Background);
            drawBase(window, "Admin Dashboard");
            sf::Text msg(font, "Select an option from the sidebar.", 16);
            msg.setFillColor(Colors::TextSecondary);
            msg.setPosition({ 350,350 }); window.draw(msg);
            window.display();
        }
        return AppScreen::Exit;
    }
};