#include "Validator.h"

bool Validator::strEqual(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i]) return false; i++;
    }
    return a[i] == b[i];
}

bool Validator::strEqualIgnoreCase(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        char ca = a[i]; char cb = b[i];
        if (ca >= 'A' && ca <= 'Z') ca += 32;
        if (cb >= 'A' && cb <= 'Z') cb += 32;
        if (ca != cb) return false;
        i++;
    }
    return a[i] == b[i];
}

void Validator::strCopy(char* dest, const char* src, int maxLen)
{
    int i = 0;
    while (src[i] != '\0' && i < maxLen - 1)
    {
        dest[i] = src[i]; i++;
    }
    dest[i] = '\0';
}

int Validator::strLen(const char* s)
{
    int i = 0;
    while (s[i] != '\0') i++;
    return i;
}

void Validator::intToStr(int num, char* buf)
{
    if (num == 0) { buf[0] = '0'; buf[1] = '\0'; return; }
    char temp[20]; int i = 0; bool neg = false;
    if (num < 0) { neg = true; num = -num; }
    while (num > 0) { temp[i++] = '0' + (num % 10); num /= 10; }
    if (neg) temp[i++] = '-';
    int j = 0;
    for (int k = i - 1; k >= 0; k--) buf[j++] = temp[k];
    buf[j] = '\0';
}

void Validator::floatToStr(float num, char* buf)
{
    int whole = (int)num;
    int decimal = (int)((num - whole) * 100);
    if (decimal < 0) decimal = -decimal;
    char wp[20], dp[10];
    intToStr(whole, wp);
    intToStr(decimal, dp);
    int i = 0;
    while (wp[i] != '\0') { buf[i] = wp[i]; i++; }
    buf[i++] = '.';
    if (decimal < 10) buf[i++] = '0';
    int j = 0;
    while (dp[j] != '\0') { buf[i++] = dp[j++]; }
    buf[i] = '\0';
}

int Validator::strToInt(const char* s)
{
    int result = 0; int i = 0; bool neg = false;
    if (s[0] == '-') { neg = true; i++; }
    while (s[i] != '\0') { result = result * 10 + (s[i] - '0'); i++; }
    return neg ? -result : result;
}

float Validator::strToFloat(const char* s)
{
    float result = 0; int i = 0; bool neg = false;
    if (s[0] == '-') { neg = true; i++; }
    while (s[i] != '\0' && s[i] != '.') { result = result * 10 + (s[i] - '0'); i++; }
    if (s[i] == '.')
    {
        i++;
        float factor = 0.1f;
        while (s[i] != '\0') { result += (s[i] - '0') * factor; factor *= 0.1f; i++; }
    }
    return neg ? -result : result;
}

bool Validator::isValidDate(const char* date)
{
    if (strLen(date) != 10) return false;
    if (date[2] != '-' || date[5] != '-') return false;
    for (int i = 0; i < 10; i++)
    {
        if (i == 2 || i == 5) continue;
        if (date[i] < '0' || date[i]>'9') return false;
    }
    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');
    int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100
        + (date[8] - '0') * 10 + (date[9] - '0');
    if (day < 1 || day>31)   return false;
    if (month < 1 || month>12) return false;
    if (year < 2026)       return false;
    return true;
}

bool Validator::isValidTimeSlot(const char* slot)
{
    const char* valid[8] = {
        "09:00","10:00","11:00","12:00",
        "13:00","14:00","15:00","16:00"
    };
    for (int i = 0; i < 8; i++)
        if (strEqual(slot, valid[i])) return true;
    return false;
}

bool Validator::isValidContact(const char* contact)
{
    if (strLen(contact) != 11) return false;
    for (int i = 0; i < 11; i++)
        if (contact[i] < '0' || contact[i]>'9') return false;
    return true;
}

bool Validator::isValidPassword(const char* password)
{
    return strLen(password) >= 6;
}

bool Validator::isPositiveFloat(const char* s)
{
    return strToFloat(s) > 0.0f;
}

bool Validator::isValidChoice(int choice, int min, int max)
{
    return choice >= min && choice <= max;
}

void Validator::appendInt(char* buf, int num)
{
    int len = strLen(buf);
    char temp[20];
    intToStr(num, temp);
    int i = 0;
    while (temp[i] != '\0') { buf[len++] = temp[i++]; }
    buf[len] = '\0';
}

void Validator::appendStr(char* buf, const char* s)
{
    int len = strLen(buf); int i = 0;
    while (s[i] != '\0') { buf[len++] = s[i++]; }
    buf[len] = '\0';
}