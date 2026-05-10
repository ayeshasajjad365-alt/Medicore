//#pragma once
//#include "AppScreen.h"
//#include "GUI.h"
//
//class LoginScreen
//{
//private:
//    sf::Font           font;
//    sf::RectangleShape panel;
//    sf::RectangleShape topBar;
//    TextInputBox       idInput;
//    TextInputBox       passInput;
//    Button             patientBtn, doctorBtn, adminBtn, loginBtn;
//    MessageBox         msgBox;
//    int                selectedRole;
//    int                failedAttempts;
//    bool               locked;
//    char               errorMsg[100];
//
//public:
//    LoginScreen() : selectedRole(0), failedAttempts(0), locked(false)
//    {
//        errorMsg[0] = '\0';
//    }
//
//    bool loadFont() { return font.openFromFile("font.ttf"); }
//
//    void setup()
//    {
//        topBar.setSize({ 1000,60 });
//        topBar.setPosition({ 0,0 });
//        topBar.setFillColor(Colors::Panel);
//
//        panel.setSize({ 460,480 });
//        panel.setPosition({ 270,100 });
//        panel.setFillColor(Colors::Panel);
//        panel.setOutlineThickness(1);
//        panel.setOutlineColor(Colors::InputBorder);
//
//        patientBtn.setup(font, "Patient", 290, 200, 130, 42, Colors::InputBg, Colors::Accent);
//        doctorBtn.setup(font, "Doctor", 435, 200, 130, 42, Colors::InputBg, Colors::Accent);
//        adminBtn.setup(font, "Admin", 580, 200, 130, 42, Colors::InputBg, Colors::Accent);
//        idInput.setup(font, "Enter your ID", 290, 288, 420, 44);
//        passInput.setup(font, "Enter your password", 290, 371, 420, 44, true);
//        loginBtn.setup(font, "LOGIN", 290, 435, 420, 48, Colors::Accent, Colors::AccentHover, 18);
//        msgBox.setup(font);
//        errorMsg[0] = '\0';
//    }
//
//    AppScreen run(sf::RenderWindow& window, HospitalSystem& system)
//    {
//        while (window.isOpen())
//        {
//            while (const std::optional event = window.pollEvent())
//            {
//                if (event->is<sf::Event::Closed>())
//                {
//                    window.close(); return AppScreen::Exit;
//                }
//
//                if (msgBox.isVisible())
//                {
//                    msgBox.handleEvent(*event, window); continue;
//                }
//
//                patientBtn.handleEvent(*event, window);
//                doctorBtn.handleEvent(*event, window);
//                adminBtn.handleEvent(*event, window);
//                loginBtn.handleEvent(*event, window);
//                idInput.handleEvent(*event, window);
//                passInput.handleEvent(*event, window);
//
//                if (patientBtn.isClicked(*event, window))
//                {
//                    selectedRole = 1;
//                    patientBtn.setup(font, "Patient", 290, 200, 130, 42, Colors::Accent, Colors::AccentHover);
//                    doctorBtn.setup(font, "Doctor", 435, 200, 130, 42, Colors::InputBg, Colors::Accent);
//                    adminBtn.setup(font, "Admin", 580, 200, 130, 42, Colors::InputBg, Colors::Accent);
//                }
//                if (doctorBtn.isClicked(*event, window))
//                {
//                    selectedRole = 2;
//                    patientBtn.setup(font, "Patient", 290, 200, 130, 42, Colors::InputBg, Colors::Accent);
//                    doctorBtn.setup(font, "Doctor", 435, 200, 130, 42, Colors::Accent, Colors::AccentHover);
//                    adminBtn.setup(font, "Admin", 580, 200, 130, 42, Colors::InputBg, Colors::Accent);
//                }
//                if (adminBtn.isClicked(*event, window))
//                {
//                    selectedRole = 3;
//                    patientBtn.setup(font, "Patient", 290, 200, 130, 42, Colors::InputBg, Colors::Accent);
//                    doctorBtn.setup(font, "Doctor", 435, 200, 130, 42, Colors::InputBg, Colors::Accent);
//                    adminBtn.setup(font, "Admin", 580, 200, 130, 42, Colors::Accent, Colors::AccentHover);
//                }
//
//                if (loginBtn.isClicked(*event, window))
//                {
//                    if (locked) { Validator::strCopy(errorMsg, "Account locked. Contact admin.", 100); continue; }
//                    if (selectedRole == 0) { Validator::strCopy(errorMsg, "Please select a role first.", 100); continue; }
//
//                    const char* idStr = idInput.getText();
//                    const char* pass = passInput.getText();
//                    int id = Validator::strToInt(idStr);
//
//                    bool success = false;
//                    if (selectedRole == 1) success = system.loginPatient(id, pass);
//                    else if (selectedRole == 2) success = system.loginDoctor(id, pass);
//                    else success = system.loginAdmin(id, pass);
//
//                    if (success)
//                    {
//                        failedAttempts = 0;
//                        errorMsg[0] = '\0';
//                        if (selectedRole == 1) return AppScreen::Patient;
//                        if (selectedRole == 2) return AppScreen::Doctor;
//                        return AppScreen::Admin;
//                    }
//                    else
//                    {
//                        failedAttempts++;
//                        char roleStr[10];
//                        if (selectedRole == 1) Validator::strCopy(roleStr, "Patient", 10);
//                        else if (selectedRole == 2) Validator::strCopy(roleStr, "Doctor", 10);
//                        else Validator::strCopy(roleStr, "Admin", 10);
//                        system.logSecurity(roleStr, idStr, "FAILED");
//                        if (failedAttempts >= 3)
//                        {
//                            locked = true;
//                            Validator::strCopy(errorMsg, "Account locked. Contact admin.", 100);
//                            system.logSecurity(roleStr, idStr, "LOCKED");
//                        }
//                        else
//                            Validator::strCopy(errorMsg, "Invalid ID or password.", 100);
//                        passInput.clear();
//                    }
//                }
//            }
//
//            window.clear(Colors::Background);
//            window.draw(topBar);
//            window.draw(panel);
//
//            sf::Text t1(font, "MediCore HMS", 24);
//            t1.setFillColor(Colors::Accent);
//            t1.setPosition({ 20,15 }); window.draw(t1);
//
//            sf::Text t2(font, "Welcome to MediCore Hospital Management System", 14);
//            t2.setFillColor(Colors::TextSecondary);
//            t2.setPosition({ 285,120 }); window.draw(t2);
//
//            sf::Text t3(font, "Select your role:", 16);
//            t3.setFillColor(Colors::TextPrimary);
//            t3.setPosition({ 290,170 }); window.draw(t3);
//
//            sf::Text t4(font, "User ID:", 14);
//            t4.setFillColor(Colors::TextSecondary);
//            t4.setPosition({ 290,265 }); window.draw(t4);
//
//            sf::Text t5(font, "Password:", 14);
//            t5.setFillColor(Colors::TextSecondary);
//            t5.setPosition({ 290,348 }); window.draw(t5);
//
//            if (errorMsg[0] != '\0')
//            {
//                sf::Text err(font, errorMsg, 14);
//                err.setFillColor(Colors::Danger);
//                err.setPosition({ 290,495 });
//                window.draw(err);
//            }
//
//            patientBtn.draw(window);
//            doctorBtn.draw(window);
//            adminBtn.draw(window);
//            idInput.draw(window);
//            passInput.draw(window);
//            loginBtn.draw(window);
//            msgBox.draw(window);
//            window.display();
//        }
//        return AppScreen::Exit;
//    }
//};


#pragma once
#include "AppScreen.h"
#include "GUI.h"

class LoginScreen
{
private:
    sf::Font           font;
    sf::RectangleShape panel;
    sf::RectangleShape topBar;
    TextInputBox       idInput;
    TextInputBox       passInput;
    Button             patientBtn, doctorBtn, adminBtn, loginBtn;
    MessageBox         msgBox;
    int                selectedRole;
    int                failedAttempts;
    bool               locked;
    char               errorMsg[100];

public:
    LoginScreen() : selectedRole(0), failedAttempts(0), locked(false)
    {
        errorMsg[0] = '\0';
    }

    bool loadFont() { return font.openFromFile("font.ttf"); }

    void setup()
    {
        topBar.setSize({ 1000,60 });
        topBar.setPosition({ 0,0 });
        topBar.setFillColor(sf::Color(0, 0, 0, 180));

        panel.setSize({ 460,500 });
        panel.setPosition({ 270,90 });
        panel.setFillColor(sf::Color(255, 255, 255, 18));
        panel.setOutlineThickness(1);
        panel.setOutlineColor(sf::Color(255, 255, 255, 40));

        patientBtn.setup(font, "Patient", 290, 210, 130, 40,
            sf::Color(255, 255, 255, 25), sf::Color(139, 92, 246, 180));
        doctorBtn.setup(font, "Doctor", 435, 210, 130, 40,
            sf::Color(255, 255, 255, 25), sf::Color(236, 72, 153, 180));
        adminBtn.setup(font, "Admin", 580, 210, 130, 40,
            sf::Color(255, 255, 255, 25), sf::Color(34, 211, 238, 180));

        idInput.setup(font, "Enter your ID", 290, 295, 420, 44);
        passInput.setup(font, "Enter your password", 290, 375, 420, 44, true);

        loginBtn.setup(font, "LOGIN", 290, 440, 420, 46,
            sf::Color(139, 92, 246, 200), sf::Color(109, 40, 217), 18);

        msgBox.setup(font);
        errorMsg[0] = '\0';
    }

    AppScreen run(sf::RenderWindow& window, HospitalSystem& system)
    {
        while (window.isOpen())
        {
            while (const std::optional event = window.pollEvent())
            {
                if (event->is<sf::Event::Closed>())
                {
                    window.close(); return AppScreen::Exit;
                }

                if (msgBox.isVisible())
                {
                    msgBox.handleEvent(*event, window); continue;
                }

                patientBtn.handleEvent(*event, window);
                doctorBtn.handleEvent(*event, window);
                adminBtn.handleEvent(*event, window);
                loginBtn.handleEvent(*event, window);
                idInput.handleEvent(*event, window);
                passInput.handleEvent(*event, window);

                if (patientBtn.isClicked(*event, window))
                {
                    selectedRole = 1;
                    patientBtn.setup(font, "Patient", 290, 210, 130, 40, sf::Color(139, 92, 246, 180), sf::Color(109, 40, 217));
                    doctorBtn.setup(font, "Doctor", 435, 210, 130, 40, sf::Color(255, 255, 255, 25), sf::Color(236, 72, 153, 180));
                    adminBtn.setup(font, "Admin", 580, 210, 130, 40, sf::Color(255, 255, 255, 25), sf::Color(34, 211, 238, 180));
                }
                if (doctorBtn.isClicked(*event, window))
                {
                    selectedRole = 2;
                    patientBtn.setup(font, "Patient", 290, 210, 130, 40, sf::Color(255, 255, 255, 25), sf::Color(139, 92, 246, 180));
                    doctorBtn.setup(font, "Doctor", 435, 210, 130, 40, sf::Color(236, 72, 153, 180), sf::Color(219, 39, 119));
                    adminBtn.setup(font, "Admin", 580, 210, 130, 40, sf::Color(255, 255, 255, 25), sf::Color(34, 211, 238, 180));
                }
                if (adminBtn.isClicked(*event, window))
                {
                    selectedRole = 3;
                    patientBtn.setup(font, "Patient", 290, 210, 130, 40, sf::Color(255, 255, 255, 25), sf::Color(139, 92, 246, 180));
                    doctorBtn.setup(font, "Doctor", 435, 210, 130, 40, sf::Color(255, 255, 255, 25), sf::Color(236, 72, 153, 180));
                    adminBtn.setup(font, "Admin", 580, 210, 130, 40, sf::Color(34, 211, 238, 180), sf::Color(6, 182, 212));
                }

                if (loginBtn.isClicked(*event, window))
                {
                    if (locked) { Validator::strCopy(errorMsg, "Account locked. Contact admin.", 100); continue; }
                    if (selectedRole == 0) { Validator::strCopy(errorMsg, "Please select a role first.", 100); continue; }

                    const char* idStr = idInput.getText();
                    const char* pass = passInput.getText();
                    int id = Validator::strToInt(idStr);

                    bool success = false;
                    if (selectedRole == 1) success = system.loginPatient(id, pass);
                    else if (selectedRole == 2) success = system.loginDoctor(id, pass);
                    else success = system.loginAdmin(id, pass);

                    if (success)
                    {
                        failedAttempts = 0;
                        errorMsg[0] = '\0';
                        if (selectedRole == 1) return AppScreen::Patient;
                        if (selectedRole == 2) return AppScreen::Doctor;
                        return AppScreen::Admin;
                    }
                    else
                    {
                        failedAttempts++;
                        char roleStr[10];
                        if (selectedRole == 1) Validator::strCopy(roleStr, "Patient", 10);
                        else if (selectedRole == 2) Validator::strCopy(roleStr, "Doctor", 10);
                        else Validator::strCopy(roleStr, "Admin", 10);
                        system.logSecurity(roleStr, idStr, "FAILED");
                        if (failedAttempts >= 3)
                        {
                            locked = true;
                            Validator::strCopy(errorMsg, "Account locked. Contact admin.", 100);
                            system.logSecurity(roleStr, idStr, "LOCKED");
                        }
                        else
                            Validator::strCopy(errorMsg, "Invalid ID or password.", 100);
                        passInput.clear();
                    }
                }
            }

            // ── DEEP DARK GRADIENT BG ─────────────────────────
            window.clear(sf::Color(5, 5, 15));

            // Background color blocks to simulate gradient
            sf::RectangleShape grad1({ 1000,350 });
            grad1.setPosition({ 0,0 });
            grad1.setFillColor(sf::Color(30, 15, 60));
            window.draw(grad1);

            sf::RectangleShape grad2({ 1000,350 });
            grad2.setPosition({ 0,350 });
            grad2.setFillColor(sf::Color(10, 30, 60));
            window.draw(grad2);

            // ── GLOW BLOBS (soft colored light sources) ───────
            // Purple glow top left
            
            for (int i = 5; i >= 1; i--)
            {
                sf::CircleShape glow((float)(80 * i));
                glow.setPosition({ (float)(-80 * i / 2 + 100),(float)(-80 * i / 2 + 150) });
               // glow.setFillColor(sf::Color(139, 92, 246, (sf::Uint8)(8 / i)));
                glow.setFillColor(sf::Color(139, 92, 246, (uint8_t)(8 / i)));
                window.draw(glow);
            }
            // Pink glow bottom right
            for (int i = 5; i >= 1; i--)
            {
                sf::CircleShape glow((float)(80 * i));
                glow.setPosition({ (float)(900 - 80 * i / 2),(float)(500 - 80 * i / 2) });
                glow.setFillColor(sf::Color(139, 92, 246, (uint8_t)(8 / i)));                window.draw(glow);
            }

            // Cyan glow top right
            for (int i = 4; i >= 1; i--)
            {
                sf::CircleShape glow((float)(60 * i));
                glow.setPosition({ (float)(850 - 60 * i / 2),(float)(50 - 60 * i / 2) });
                glow.setFillColor(sf::Color(139, 92, 246, (uint8_t)(8 / i)));                window.draw(glow);
            }

            // Orange glow bottom left
            for (int i = 4; i >= 1; i--)
            {
                sf::CircleShape glow((float)(60 * i));
                glow.setPosition({ (float)(100 - 60 * i / 2),(float)(550 - 60 * i / 2) });
                glow.setFillColor(sf::Color(139, 92, 246, (uint8_t)(8 / i)));                window.draw(glow);
            }

            // ── GLASS CARD SHADOW ─────────────────────────────
            sf::RectangleShape shadow({ 468,508 });
            shadow.setPosition({ 274,94 });
            shadow.setFillColor(sf::Color(0, 0, 0, 60));
            window.draw(shadow);

            // ── GLASS CARD ────────────────────────────────────
            window.draw(panel);

            // Glass shine line at top of card
            sf::RectangleShape shine({ 460,1 });
            shine.setPosition({ 270,90 });
            shine.setFillColor(sf::Color(255, 255, 255, 60));
            window.draw(shine);

            // Colored top accent line on card
            sf::RectangleShape accentLine({ 153,3 });
            accentLine.setPosition({ 270,90 });
            accentLine.setFillColor(sf::Color(139, 92, 246));
            window.draw(accentLine);

            sf::RectangleShape accentLine2({ 154,3 });
            accentLine2.setPosition({ 423,90 });
            accentLine2.setFillColor(sf::Color(236, 72, 153));
            window.draw(accentLine2);

            sf::RectangleShape accentLine3({ 153,3 });
            accentLine3.setPosition({ 577,90 });
            accentLine3.setFillColor(sf::Color(34, 211, 238));
            window.draw(accentLine3);

            // ── TOP BAR ───────────────────────────────────────
            window.draw(topBar);

            // Top bar glass shine
            sf::RectangleShape barShine({ 1000,1 });
            barShine.setPosition({ 0,60 });
            barShine.setFillColor(sf::Color(255, 255, 255, 20));
            window.draw(barShine);

            // ── LOGO ──────────────────────────────────────────
            sf::Text logo(font, "MediCore", 22);
            logo.setFillColor(sf::Color(255, 255, 255));
            logo.setPosition({ 20,18 });
            window.draw(logo);

            // Logo accent dot
            sf::RectangleShape logoDot({ 6,6 });
            logoDot.setPosition({ 118,22 });
            logoDot.setFillColor(sf::Color(139, 92, 246));
            window.draw(logoDot);

            sf::Text logoSub(font, "HMS", 22);
            logoSub.setFillColor(sf::Color(139, 92, 246));
            logoSub.setPosition({ 130,18 });
            window.draw(logoSub);

            sf::Text version(font, "v1.0", 12);
            version.setFillColor(sf::Color(255, 255, 255, 60));
            version.setPosition({ 870,24 });
            window.draw(version);

            // ── LEFT SIDE CONTENT ─────────────────────────────
            sf::Text leftBig(font, "Welcome\nBack.", 44);
            leftBig.setFillColor(sf::Color(255, 255, 255));
            leftBig.setPosition({ 40,160 });
            window.draw(leftBig);

            sf::Text leftSub(font, "Sign in to access the\nhospital management\nsystem.", 16);
            leftSub.setFillColor(sf::Color(255, 255, 255, 120));
            leftSub.setPosition({ 40,310 });
            window.draw(leftSub);

            // Small colored pills
            sf::RectangleShape pill1({ 8,8 });
            pill1.setPosition({ 40,430 });
            pill1.setFillColor(sf::Color(139, 92, 246));
            window.draw(pill1);
            sf::Text pill1t(font, "Patients", 13);
            pill1t.setFillColor(sf::Color(255, 255, 255, 150));
            pill1t.setPosition({ 56,428 });
            window.draw(pill1t);

            sf::RectangleShape pill2({ 8,8 });
            pill2.setPosition({ 40,455 });
            pill2.setFillColor(sf::Color(236, 72, 153));
            window.draw(pill2);
            sf::Text pill2t(font, "Doctors", 13);
            pill2t.setFillColor(sf::Color(255, 255, 255, 150));
            pill2t.setPosition({ 56,453 });
            window.draw(pill2t);

            sf::RectangleShape pill3({ 8,8 });
            pill3.setPosition({ 40,480 });
            pill3.setFillColor(sf::Color(34, 211, 238));
            window.draw(pill3);
            sf::Text pill3t(font, "Admin", 13);
            pill3t.setFillColor(sf::Color(255, 255, 255, 150));
            pill3t.setPosition({ 56,478 });
            window.draw(pill3t);

            sf::RectangleShape pill4({ 8,8 });
            pill4.setPosition({ 40,505 });
            pill4.setFillColor(sf::Color(52, 211, 153));
            window.draw(pill4);
            sf::Text pill4t(font, "Billing & Records", 13);
            pill4t.setFillColor(sf::Color(255, 255, 255, 150));
            pill4t.setPosition({ 56,503 });
            window.draw(pill4t);

            // Vertical separator
            sf::RectangleShape sep({ 1,500 });
            sep.setPosition({ 255,100 });
            sep.setFillColor(sf::Color(255, 255, 255, 15));
            window.draw(sep);

            // ── CARD CONTENT ──────────────────────────────────
            sf::Text cardTitle(font, "Sign In", 24);
            cardTitle.setFillColor(sf::Color(255, 255, 255));
            cardTitle.setPosition({ 290,100 });
            window.draw(cardTitle);

            sf::Text cardSub(font, "Choose your role to continue", 13);
            cardSub.setFillColor(sf::Color(255, 255, 255, 100));
            cardSub.setPosition({ 290,132 });
            window.draw(cardSub);

            // Divider under subtitle
            sf::RectangleShape cardDiv({ 420,1 });
            cardDiv.setPosition({ 290,155 });
            cardDiv.setFillColor(sf::Color(255, 255, 255, 20));
            window.draw(cardDiv);

            sf::Text roleLabel(font, "Select Role", 12);
            roleLabel.setFillColor(sf::Color(255, 255, 255, 100));
            roleLabel.setPosition({ 290,185 });
            window.draw(roleLabel);

            patientBtn.draw(window);
            doctorBtn.draw(window);
            adminBtn.draw(window);

            // Divider
            sf::RectangleShape div2({ 420,1 });
            div2.setPosition({ 290,260 });
            div2.setFillColor(sf::Color(255, 255, 255, 20));
            window.draw(div2);

            sf::Text idLabel(font, "User ID", 12);
            idLabel.setFillColor(sf::Color(255, 255, 255, 100));
            idLabel.setPosition({ 290,270 });
            window.draw(idLabel);
            idInput.draw(window);

            sf::Text passLabel(font, "Password", 12);
            passLabel.setFillColor(sf::Color(255, 255, 255, 100));
            passLabel.setPosition({ 290,352 });
            window.draw(passLabel);
            passInput.draw(window);

            loginBtn.draw(window);

            if (errorMsg[0] != '\0')
            {
                sf::RectangleShape errBg({ 420,28 });
                errBg.setPosition({ 290,494 });
                errBg.setFillColor(sf::Color(244, 63, 94, 30));
                errBg.setOutlineThickness(1);
                errBg.setOutlineColor(sf::Color(244, 63, 94, 150));
                window.draw(errBg);
                sf::Text err(font, errorMsg, 12);
                err.setFillColor(sf::Color(251, 113, 133));
                err.setPosition({ 298,500 });
                window.draw(err);
            }

            msgBox.draw(window);
            window.display();
        }
        return AppScreen::Exit;
    }
};