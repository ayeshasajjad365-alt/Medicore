#pragma once
#include "AppScreen.h"
#include "GUI.h"

class PatientScreen
{
private:
    sf::Font           font;
    sf::RectangleShape topBar;
    sf::RectangleShape sidebar;
    char               welcomeStr[100];
    char               balanceStr[50];

    Button bookBtn, cancelBtn, viewAptBtn;
    Button medRecBtn, billsBtn, payBillBtn;
    Button topUpBtn, logoutBtn, actionBtn;

    TextInputBox input1, input2, input3;
    MessageBox   msgBox;

public:
    PatientScreen()
    {
        welcomeStr[0] = '\0'; balanceStr[0] = '\0';
    }

    bool loadFont() { return font.openFromFile("font.ttf"); }

    void updateBalance(float balance)
    {
        balanceStr[0] = '\0';
        Validator::appendStr(balanceStr, "Balance: PKR ");
        char tmp[20];
        Validator::floatToStr(balance, tmp);
        Validator::appendStr(balanceStr, tmp);
    }

    void setup(const char* patientName, float balance)
    {
        topBar.setSize({ 1000,60 });
        topBar.setPosition({ 0,0 });
        topBar.setFillColor(Colors::Panel);

        sidebar.setSize({ 200,640 });
        sidebar.setPosition({ 0,60 });
        sidebar.setFillColor(Colors::Panel);

        welcomeStr[0] = '\0';
        Validator::appendStr(welcomeStr, "Welcome, ");
        Validator::appendStr(welcomeStr, patientName);
        updateBalance(balance);

        bookBtn.setup(font, "Book Appointment", 10, 80, 180, 44, sf::Color(139, 92, 246), sf::Color(109, 40, 217), 12);
        cancelBtn.setup(font, "Cancel Appointment", 10, 134, 180, 44, sf::Color(236, 72, 153), sf::Color(219, 39, 119), 12);
        viewAptBtn.setup(font, "My Appointments", 10, 188, 180, 44, sf::Color(59, 130, 246), sf::Color(37, 99, 235), 12);
        medRecBtn.setup(font, "Medical Records", 10, 242, 180, 44, sf::Color(249, 115, 22), sf::Color(234, 88, 12), 12);
        billsBtn.setup(font, "My Bills", 10, 296, 180, 44, sf::Color(52, 211, 153), sf::Color(16, 185, 129), 12);
        payBillBtn.setup(font, "Pay Bill", 10, 350, 180, 44, sf::Color(251, 191, 36), sf::Color(217, 119, 6), 12);
        topUpBtn.setup(font, "Top Up Balance", 10, 404, 180, 44, sf::Color(20, 184, 166), sf::Color(13, 148, 136), 12);
        logoutBtn.setup(font, "Logout", 10, 620, 180, 44, sf::Color(244, 63, 94), sf::Color(190, 18, 60), 14);
       /* bookBtn.setup(font, "Book Appointment", 10, 80, 180, 44, Colors::InputBg, Colors::Accent, 12);
        cancelBtn.setup(font, "Cancel Appointment", 10, 134, 180, 44, Colors::InputBg, Colors::Accent, 12);
        viewAptBtn.setup(font, "My Appointments", 10, 188, 180, 44, Colors::InputBg, Colors::Accent, 12);
        medRecBtn.setup(font, "Medical Records", 10, 242, 180, 44, Colors::InputBg, Colors::Accent, 12);
        billsBtn.setup(font, "My Bills", 10, 296, 180, 44, Colors::InputBg, Colors::Accent, 12);
        payBillBtn.setup(font, "Pay Bill", 10, 350, 180, 44, Colors::InputBg, Colors::Accent, 12);
        topUpBtn.setup(font, "Top Up Balance", 10, 404, 180, 44, Colors::InputBg, Colors::Accent, 12);
        logoutBtn.setup(font, "Logout", 10, 620, 180, 44, Colors::DangerBtn, Colors::Danger, 14);*/
        actionBtn.setup(font, "Submit", 230, 300, 200, 44, Colors::Accent, Colors::AccentHover);

        input1.setup(font, "Enter value...", 230, 160, 550, 44);
        input2.setup(font, "Enter value...", 230, 220, 550, 44);
        input3.setup(font, "Enter value...", 230, 280, 550, 44);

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

        sf::Text t3(font, balanceStr, 14);
        t3.setFillColor(Colors::Success);
        t3.setPosition({ 650,20 }); window.draw(t3);

        sf::Text t4(font, title, 20);
        t4.setFillColor(Colors::TextPrimary);
        t4.setPosition({ 230,75 }); window.draw(t4);

        bookBtn.draw(window); cancelBtn.draw(window);
        viewAptBtn.draw(window); medRecBtn.draw(window);
        billsBtn.draw(window); payBillBtn.draw(window);
        topUpBtn.draw(window); logoutBtn.draw(window);
    }

    void handleSidebar(const sf::Event& ev, sf::RenderWindow& w)
    {
        bookBtn.handleEvent(ev, w); cancelBtn.handleEvent(ev, w);
        viewAptBtn.handleEvent(ev, w); medRecBtn.handleEvent(ev, w);
        billsBtn.handleEvent(ev, w); payBillBtn.handleEvent(ev, w);
        topUpBtn.handleEvent(ev, w); logoutBtn.handleEvent(ev, w);
    }

    void runBookPanel(sf::RenderWindow& window,
        HospitalSystem& system, int patientId)
    {
        input1.setup(font, "Specialization (e.g. Cardiology)", 230, 160, 550, 44);
        input2.setup(font, "Doctor ID", 230, 240, 200, 44);
        input3.setup(font, "Date (DD-MM-YYYY)", 230, 320, 300, 44);
        TextInputBox slotInput;
        slotInput.setup(font, "Time Slot (e.g. 09:00)", 230, 400, 300, 44);
        actionBtn.setup(font, "Book Appointment", 230, 460, 220, 44,
            Colors::Accent, Colors::AccentHover);

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                if (msgBox.isVisible()) { msgBox.handleEvent(*ev, window); continue; }
                handleSidebar(*ev, window);
                input1.handleEvent(*ev, window);
                input2.handleEvent(*ev, window);
                input3.handleEvent(*ev, window);
                slotInput.handleEvent(*ev, window);
                actionBtn.handleEvent(*ev, window);
                if (cancelBtn.isClicked(*ev, window)) { runCancelPanel(window, system, patientId); return; }
                if (viewAptBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 3); return; }
                if (medRecBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 4); return; }
                if (billsBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 5); return; }
                if (payBillBtn.isClicked(*ev, window)) { runSimplePanel(window, system, patientId, 6); return; }
                if (topUpBtn.isClicked(*ev, window)) { runSimplePanel(window, system, patientId, 7); return; }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
                if (actionBtn.isClicked(*ev, window))
                {
                    if (!Validator::isValidDate(input3.getText()))
                    {
                        msgBox.show("Invalid date. Use DD-MM-YYYY."); continue;
                    }
                    if (!Validator::isValidTimeSlot(slotInput.getText()))
                    {
                        msgBox.show("Invalid time slot."); continue;
                    }
                    int docId = Validator::strToInt(input2.getText());
                    try
                    {
                        bool ok = system.bookAppointment(patientId, docId,
                            input3.getText(), slotInput.getText());
                        if (ok)
                        {
                            msgBox.show("Appointment booked successfully!");
                            Patient* p = system.getLoggedInPatient();
                            if (p) updateBalance(p->getBalance());
                            input1.clear(); input2.clear();
                            input3.clear(); slotInput.clear();
                        }
                        else msgBox.show("Doctor not found.");
                    }
                    catch (SlotUnavailableException& e) { msgBox.show(e.what()); }
                    catch (InsufficientFundsException& e) { msgBox.show(e.what()); }
                }
            }

            char resBuf[300]; resBuf[0] = '\0';
            Doctor* docs[20];
            int dc = system.getDoctorsBySpec(input1.getText(), docs, 20);
            if (dc > 0)
            {
                Validator::appendStr(resBuf, "Doctors: ");
                for (int i = 0; i < dc && i < 4; i++)
                {
                    Validator::appendInt(resBuf, docs[i]->getId());
                    Validator::appendStr(resBuf, ". ");
                    Validator::appendStr(resBuf, docs[i]->getName());
                    Validator::appendStr(resBuf, "  ");
                }
            }

            window.clear(Colors::Background);
            drawBase(window, "Book Appointment");
            sf::Text l1(font, "Specialization:", 14);
            l1.setFillColor(Colors::TextSecondary);
            l1.setPosition({ 230,140 }); window.draw(l1);
            input1.draw(window);
            sf::Text docList(font, resBuf, 12);
            docList.setFillColor(Colors::Accent);
            docList.setPosition({ 230,210 }); window.draw(docList);
            sf::Text l2(font, "Doctor ID:", 14);
            l2.setFillColor(Colors::TextSecondary);
            l2.setPosition({ 230,222 }); window.draw(l2);
            input2.draw(window);
            sf::Text l3(font, "Date (DD-MM-YYYY):", 14);
            l3.setFillColor(Colors::TextSecondary);
            l3.setPosition({ 230,302 }); window.draw(l3);
            input3.draw(window);
            sf::Text l4(font, "Time Slot:", 14);
            l4.setFillColor(Colors::TextSecondary);
            l4.setPosition({ 230,382 }); window.draw(l4);
            slotInput.draw(window);
            actionBtn.draw(window);
            msgBox.draw(window);
            window.display();
        }
    }

    void runCancelPanel(sf::RenderWindow& window,
        HospitalSystem& system, int patientId)
    {
        input1.setup(font, "Appointment ID to cancel", 230, 160, 300, 44);
        actionBtn.setup(font, "Cancel Appointment", 230, 220, 220, 44,
            Colors::DangerBtn, Colors::Danger);

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                if (msgBox.isVisible()) { msgBox.handleEvent(*ev, window); continue; }
                handleSidebar(*ev, window);
                input1.handleEvent(*ev, window);
                actionBtn.handleEvent(*ev, window);
                if (bookBtn.isClicked(*ev, window)) { runBookPanel(window, system, patientId); return; }
                if (viewAptBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 3); return; }
                if (medRecBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 4); return; }
                if (billsBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 5); return; }
                if (payBillBtn.isClicked(*ev, window)) { runSimplePanel(window, system, patientId, 6); return; }
                if (topUpBtn.isClicked(*ev, window)) { runSimplePanel(window, system, patientId, 7); return; }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
                if (actionBtn.isClicked(*ev, window))
                {
                    int aptId = Validator::strToInt(input1.getText());
                    bool ok = system.cancelAppointment(patientId, aptId);
                    if (ok)
                    {
                        msgBox.show("Appointment cancelled. Fee refunded.");
                        Patient* p = system.getLoggedInPatient();
                        if (p) updateBalance(p->getBalance());
                        input1.clear();
                    }
                    else msgBox.show("Invalid appointment ID.");
                }
            }
            window.clear(Colors::Background);
            drawBase(window, "Cancel Appointment");
            sf::Text l(font, "Appointment ID:", 14);
            l.setFillColor(Colors::TextSecondary);
            l.setPosition({ 230,140 }); window.draw(l);
            input1.draw(window);
            actionBtn.draw(window);
            msgBox.draw(window);
            window.display();
        }
    }

    void runSimplePanel(sf::RenderWindow& window,
        HospitalSystem& system,
        int patientId, int type)
    {
        char labelStr[60];
        if (type == 6) Validator::strCopy(labelStr, "Bill ID to pay:", 60);
        else        Validator::strCopy(labelStr, "Amount to add (PKR):", 60);
        input1.setup(font, "Enter value...", 230, 160, 300, 44);
        if (type == 6)
            actionBtn.setup(font, "Pay Bill", 230, 220, 180, 44,
                Colors::SuccessBtn, Colors::Success);
        else
            actionBtn.setup(font, "Top Up", 230, 220, 180, 44,
                Colors::Accent, Colors::AccentHover);

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                if (msgBox.isVisible()) { msgBox.handleEvent(*ev, window); continue; }
                handleSidebar(*ev, window);
                input1.handleEvent(*ev, window);
                actionBtn.handleEvent(*ev, window);
                if (bookBtn.isClicked(*ev, window)) { runBookPanel(window, system, patientId); return; }
                if (cancelBtn.isClicked(*ev, window)) { runCancelPanel(window, system, patientId); return; }
                if (viewAptBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 3); return; }
                if (medRecBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 4); return; }
                if (billsBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 5); return; }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
                if (actionBtn.isClicked(*ev, window))
                {
                    if (type == 6)
                    {
                        int billId = Validator::strToInt(input1.getText());
                        try
                        {
                            bool ok = system.payBill(patientId, billId);
                            if (ok)
                            {
                                msgBox.show("Bill paid successfully!");
                                Patient* p = system.getLoggedInPatient();
                                if (p) updateBalance(p->getBalance());
                                input1.clear();
                            }
                            else msgBox.show("Invalid bill ID.");
                        }
                        catch (InsufficientFundsException& e) { msgBox.show(e.what()); }
                    }
                    else
                    {
                        float amt = Validator::strToFloat(input1.getText());
                        if (amt <= 0) { msgBox.show("Enter a positive amount."); continue; }
                        system.topUpBalance(patientId, amt);
                        Patient* p = system.getLoggedInPatient();
                        if (p) updateBalance(p->getBalance());
                        msgBox.show("Balance updated!");
                        input1.clear();
                    }
                }
            }
            window.clear(Colors::Background);
            const char* title = (type == 6) ? "Pay Bill" : "Top Up Balance";
            drawBase(window, title);
            sf::Text l(font, labelStr, 14);
            l.setFillColor(Colors::TextSecondary);
            l.setPosition({ 230,140 }); window.draw(l);
            input1.draw(window);
            actionBtn.draw(window);
            msgBox.draw(window);
            window.display();
        }
    }

    void runListPanel(sf::RenderWindow& window,
        HospitalSystem& system,
        int patientId, int type)
    {
        char listLines[30][200];
        int lc = 0;

        if (type == 3)
        {
            Validator::strCopy(listLines[lc++], "ID | Doctor | Date | Slot | Status", 200);
            Validator::strCopy(listLines[lc++], "-------------------------------------------", 200);
            for (int i = 0; i < system.getAppointments().size(); i++)
            {
                Appointment* a = system.getAppointments().get(i);
                if (a->getPatientId() != patientId) continue;
                char line[200]; line[0] = '\0';
                Validator::appendInt(line, a->getAppointmentId());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, a->getDoctorName());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, a->getDate());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, a->getTimeSlot());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, a->getStatus());
                Validator::strCopy(listLines[lc++], line, 200);
                if (lc >= 28) break;
            }
            if (lc <= 2) Validator::strCopy(listLines[lc++], "No appointments found.", 200);
        }
        else if (type == 4)
        {
            Validator::strCopy(listLines[lc++], "Date | Doctor | Medicines", 200);
            Validator::strCopy(listLines[lc++], "-------------------------------------------", 200);
            for (int i = 0; i < system.getPrescriptions().size(); i++)
            {
                Prescription* p = system.getPrescriptions().get(i);
                if (p->getPatientId() != patientId) continue;
                char line[200]; line[0] = '\0';
                Validator::appendStr(line, p->getDate());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, p->getDoctorName());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, p->getMedicines());
                Validator::strCopy(listLines[lc++], line, 200);
                if (lc >= 28) break;
            }
            if (lc <= 2) Validator::strCopy(listLines[lc++], "No medical records found.", 200);
        }
        else if (type == 5)
        {
            Validator::strCopy(listLines[lc++], "BillID | AptID | Amount | Status | Date", 200);
            Validator::strCopy(listLines[lc++], "-------------------------------------------", 200);
            float total = 0;
            for (int i = 0; i < system.getBills().size(); i++)
            {
                Bill* b = system.getBills().get(i);
                if (b->getPatientId() != patientId) continue;
                char line[200]; line[0] = '\0';
                Validator::appendInt(line, b->getBillId());
                Validator::appendStr(line, " | ");
                Validator::appendInt(line, b->getAppointmentId());
                Validator::appendStr(line, " | PKR ");
                char amt[20]; Validator::floatToStr(b->getAmount(), amt);
                Validator::appendStr(line, amt);
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, b->getStatus());
                Validator::appendStr(line, " | ");
                Validator::appendStr(line, b->getDate());
                Validator::strCopy(listLines[lc++], line, 200);
                if (Validator::strEqual(b->getStatus(), "unpaid")) total += b->getAmount();
                if (lc >= 27) break;
            }
            char tl[100]; tl[0] = '\0';
            Validator::appendStr(tl, "Total Unpaid: PKR ");
            char t[20]; Validator::floatToStr(total, t);
            Validator::appendStr(tl, t);
            Validator::strCopy(listLines[lc++], tl, 200);
            if (lc <= 3) Validator::strCopy(listLines[lc++], "No bills found.", 200);
        }

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>()) { window.close(); return; }
                handleSidebar(*ev, window);
                if (bookBtn.isClicked(*ev, window)) { runBookPanel(window, system, patientId); return; }
                if (cancelBtn.isClicked(*ev, window)) { runCancelPanel(window, system, patientId); return; }
                if (type != 3 && viewAptBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 3); return; }
                if (type != 4 && medRecBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 4); return; }
                if (type != 5 && billsBtn.isClicked(*ev, window)) { runListPanel(window, system, patientId, 5); return; }
                if (payBillBtn.isClicked(*ev, window)) { runSimplePanel(window, system, patientId, 6); return; }
                if (topUpBtn.isClicked(*ev, window)) { runSimplePanel(window, system, patientId, 7); return; }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return; }
            }
            const char* title = (type == 3) ? "My Appointments" : (type == 4) ? "Medical Records" : "My Bills";
            window.clear(Colors::Background);
            drawBase(window, title);
            for (int i = 0; i < lc; i++)
            {
                sf::Text line(font, listLines[i], 13);
                line.setFillColor(i < 2 ? Colors::Accent : Colors::TextPrimary);
                line.setPosition({ 230,(float)(95 + i * 22) });
                window.draw(line);
            }
            msgBox.draw(window);
            window.display();
        }
    }

    AppScreen run(sf::RenderWindow& window, HospitalSystem& system)
    {
        Patient* p = system.getLoggedInPatient();
        if (!p) return AppScreen::Login;
        setup(p->getName(), p->getBalance());

        while (window.isOpen())
        {
            while (const std::optional ev = window.pollEvent())
            {
                if (ev->is<sf::Event::Closed>())
                {
                    window.close(); return AppScreen::Exit;
                }
                handleSidebar(*ev, window);
                if (bookBtn.isClicked(*ev, window)) { runBookPanel(window, system, p->getId()); }
                if (cancelBtn.isClicked(*ev, window)) { runCancelPanel(window, system, p->getId()); }
                if (viewAptBtn.isClicked(*ev, window)) { runListPanel(window, system, p->getId(), 3); }
                if (medRecBtn.isClicked(*ev, window)) { runListPanel(window, system, p->getId(), 4); }
                if (billsBtn.isClicked(*ev, window)) { runListPanel(window, system, p->getId(), 5); }
                if (payBillBtn.isClicked(*ev, window)) { runSimplePanel(window, system, p->getId(), 6); }
                if (topUpBtn.isClicked(*ev, window)) { runSimplePanel(window, system, p->getId(), 7); }
                if (logoutBtn.isClicked(*ev, window)) { system.logout(); return AppScreen::Login; }
            }
            window.clear(Colors::Background);
            drawBase(window, "Patient Dashboard");
            sf::Text msg(font, "Select an option from the sidebar.", 16);
            msg.setFillColor(Colors::TextSecondary);
            msg.setPosition({ 350,350 }); window.draw(msg);
            msgBox.draw(window);
            window.display();
        }
        return AppScreen::Exit;
    }
};