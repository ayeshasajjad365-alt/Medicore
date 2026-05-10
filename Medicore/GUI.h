#pragma warning(disable: 4996)
#pragma once
#include <SFML/Graphics.hpp>
#include "AppScreen.h"
#include "HospitalSystem.h"

//namespace Colors
//{
//    const sf::Color Background = sf::Color(15, 23, 42);
//    const sf::Color Panel = sf::Color(30, 41, 59);
//    const sf::Color Accent = sf::Color(56, 189, 248);
//    const sf::Color AccentHover = sf::Color(14, 165, 233);
//    const sf::Color Success = sf::Color(34, 197, 94);
//    const sf::Color Danger = sf::Color(239, 68, 68);
//    const sf::Color Warning = sf::Color(251, 191, 36);
//    const sf::Color TextPrimary = sf::Color(248, 250, 252);
//    const sf::Color TextSecondary = sf::Color(148, 163, 184);
//    const sf::Color InputBg = sf::Color(51, 65, 85);
//    const sf::Color InputBorder = sf::Color(71, 85, 105);
//    const sf::Color InputActive = sf::Color(56, 189, 248);
//    const sf::Color ButtonText = sf::Color(255, 255, 255);
//    const sf::Color DangerBtn = sf::Color(220, 38, 38);
//    const sf::Color SuccessBtn = sf::Color(22, 163, 74);
//}
namespace Colors
{
    const sf::Color Background = sf::Color(8, 8, 20);
    const sf::Color Panel = sf::Color(18, 18, 40);
    const sf::Color Accent = sf::Color(139, 92, 246);
    const sf::Color AccentHover = sf::Color(109, 40, 217);
    const sf::Color Success = sf::Color(52, 211, 153);
    const sf::Color Danger = sf::Color(251, 113, 133);
    const sf::Color Warning = sf::Color(251, 191, 36);
    const sf::Color TextPrimary = sf::Color(255, 255, 255);
    const sf::Color TextSecondary = sf::Color(196, 181, 253);
    const sf::Color InputBg = sf::Color(25, 25, 55);
    const sf::Color InputBorder = sf::Color(139, 92, 246);
    const sf::Color InputActive = sf::Color(236, 72, 153);
    const sf::Color ButtonText = sf::Color(255, 255, 255);
    const sf::Color DangerBtn = sf::Color(244, 63, 94);
    const sf::Color SuccessBtn = sf::Color(16, 185, 129);
}

class Button
{
private:
    sf::RectangleShape shape;
    sf::Color          normalColor;
    sf::Color          hoverColor;
    const sf::Font* fontPtr;
    char               labelStr[100];
    unsigned int       fontSize;
    float              posX, posY, width, height;

public:
    Button() : fontPtr(nullptr), fontSize(16),
        posX(0), posY(0), width(0), height(0)
    {
        labelStr[0] = '\0';
    }

    void setup(const sf::Font& font, const char* text,
        float x, float y, float w, float h,
        sf::Color bgColor = Colors::Accent,
        sf::Color hoverCol = Colors::AccentHover,
        unsigned int fs = 16)
    {
        fontPtr = &font;
        normalColor = bgColor;
        hoverColor = hoverCol;
        fontSize = fs;
        posX = x; posY = y; width = w; height = h;
        int i = 0;
        while (text[i] != '\0' && i < 99) { labelStr[i] = text[i]; i++; }
        labelStr[i] = '\0';
        shape.setSize({ w,h });
        shape.setPosition({ x,y });
        shape.setFillColor(bgColor);
    }

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window)
    {
        sf::Vector2i mouse = sf::Mouse::getPosition(window);
        sf::FloatRect bounds = shape.getGlobalBounds();
        bool hovered = bounds.contains({ (float)mouse.x,(float)mouse.y });
        shape.setFillColor(hovered ? hoverColor : normalColor);
    }

    bool isClicked(const sf::Event& event, const sf::RenderWindow& window)
    {
        if (const auto* me = event.getIf<sf::Event::MouseButtonPressed>())
            if (me->button == sf::Mouse::Button::Left)
            {
                sf::FloatRect bounds = shape.getGlobalBounds();
                return bounds.contains({ (float)me->position.x,(float)me->position.y });
            }
        return false;
    }

    void draw(sf::RenderWindow& window)
    {
        window.draw(shape);
        if (!fontPtr) return;
        sf::Text label(*fontPtr, labelStr, fontSize);
        label.setFillColor(Colors::ButtonText);
        sf::FloatRect tb = label.getLocalBounds();
        label.setOrigin({ tb.position.x + tb.size.x / 2.f,
                         tb.position.y + tb.size.y / 2.f });
        label.setPosition({ posX + width / 2.f,posY + height / 2.f });
        window.draw(label);
    }

    void setText(const char* text)
    {
        int i = 0;
        while (text[i] != '\0' && i < 99) { labelStr[i] = text[i]; i++; }
        labelStr[i] = '\0';
    }
};

class TextInputBox
{
private:
    sf::RectangleShape shape;
    char               buffer[256];
    char               placeholder[100];
    int                bufLen;
    bool               active;
    bool               isPassword;
    sf::Clock          cursorClock;
    const sf::Font* fontPtr;
    float              posX, posY, width, height;

public:
    TextInputBox() : bufLen(0), active(false),
        isPassword(false), fontPtr(nullptr),
        posX(0), posY(0), width(0), height(0)
    {
        buffer[0] = '\0'; placeholder[0] = '\0';
    }

    void setup(const sf::Font& font, const char* ph,
        float x, float y, float w, float h,
        bool password = false)
    {
        fontPtr = &font;
        isPassword = password;
        posX = x; posY = y; width = w; height = h;
        int i = 0;
        while (ph[i] != '\0' && i < 99) { placeholder[i] = ph[i]; i++; }
        placeholder[i] = '\0';
        shape.setSize({ w,h });
        shape.setPosition({ x,y });
        shape.setFillColor(Colors::InputBg);
        shape.setOutlineThickness(2);
        shape.setOutlineColor(Colors::InputBorder);
    }

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window)
    {
        if (const auto* me = event.getIf<sf::Event::MouseButtonPressed>())
        {
            sf::FloatRect bounds = shape.getGlobalBounds();
            active = bounds.contains({ (float)me->position.x,(float)me->position.y });
            shape.setOutlineColor(active ? Colors::InputActive : Colors::InputBorder);
        }
        if (!active) return;
        if (const auto* ke = event.getIf<sf::Event::KeyPressed>())
            if (ke->code == sf::Keyboard::Key::Backspace && bufLen > 0)
                buffer[--bufLen] = '\0';
        if (const auto* te = event.getIf<sf::Event::TextEntered>())
        {
            char c = (char)te->unicode;
            if (c >= 32 && c < 127 && bufLen < 255)
            {
                buffer[bufLen++] = c; buffer[bufLen] = '\0';
            }
        }
    }

    void draw(sf::RenderWindow& window)
    {
        window.draw(shape);
        if (!fontPtr) return;
        float textY = posY + height / 2.f - 10;
        if (bufLen == 0)
        {
            sf::Text ph(*fontPtr, placeholder, 16);
            ph.setFillColor(Colors::TextSecondary);
            ph.setPosition({ posX + 12,textY });
            window.draw(ph);
        }
        else
        {
            char display[256];
            if (isPassword)
            {
                for (int i = 0; i < bufLen; i++) display[i] = '*'; display[bufLen] = '\0';
            }
            else
            {
                int i = 0; while (buffer[i] != '\0') { display[i] = buffer[i]; i++; } display[i] = '\0';
            }
            sf::Text txt(*fontPtr, display, 16);
            txt.setFillColor(Colors::TextPrimary);
            txt.setPosition({ posX + 12,textY });
            window.draw(txt);
        }
        if (active)
        {
            if (cursorClock.getElapsedTime().asSeconds() >= 1.0f)
                cursorClock.restart();
            if (cursorClock.getElapsedTime().asSeconds() < 0.5f)
            {
                sf::RectangleShape cursor({ 2,20 });
                float cx = posX + 12;
                if (bufLen > 0)
                {
                    sf::Text tmp(*fontPtr, buffer, 16);
                    cx = posX + 12 + tmp.getLocalBounds().size.x + 2;
                }
                cursor.setPosition({ cx,posY + 12 });
                cursor.setFillColor(Colors::Accent);
                window.draw(cursor);
            }
        }
    }

    const char* getText() const { return buffer; }
    void clear() { bufLen = 0; buffer[0] = '\0'; }
    void setActive(bool a)
    {
        active = a;
        shape.setOutlineColor(active ? Colors::InputActive : Colors::InputBorder);
    }
};

class MessageBox
{
private:
    sf::RectangleShape panel;
    char               msgStr[300];
    Button             okButton;
    bool               visible;
    const sf::Font* fontPtr;

public:
    MessageBox() : visible(false), fontPtr(nullptr)
    {
        msgStr[0] = '\0';
    }

    void setup(const sf::Font& font)
    {
        fontPtr = &font;
        panel.setSize({ 500,180 });
        panel.setPosition({ 250,260 });
        panel.setFillColor(Colors::Panel);
        panel.setOutlineThickness(2);
        panel.setOutlineColor(Colors::Accent);
        okButton.setup(font, "OK", 400, 400, 150, 40,
            Colors::Accent, Colors::AccentHover);
    }

    void show(const char* msg)
    {
        int i = 0;
        while (msg[i] != '\0' && i < 299) { msgStr[i] = msg[i]; i++; }
        msgStr[i] = '\0';
        visible = true;
    }

    bool isVisible() const { return visible; }

    void handleEvent(const sf::Event& event, sf::RenderWindow& window)
    {
        if (!visible) return;
        okButton.handleEvent(event, window);
        if (okButton.isClicked(event, window)) visible = false;
    }

    void draw(sf::RenderWindow& window)
    {
        if (!visible || !fontPtr) return;
        window.draw(panel);
        sf::Text msg(*fontPtr, msgStr, 15);
        msg.setFillColor(Colors::TextPrimary);
        msg.setPosition({ 270,290 });
        window.draw(msg);
        okButton.draw(window);
    }
};