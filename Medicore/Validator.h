#pragma once
#include "Exceptions.h"

class Validator
{
public:
    static bool  strEqual(const char* a, const char* b);
    static bool  strEqualIgnoreCase(const char* a, const char* b);
    static void  strCopy(char* dest, const char* src, int maxLen);
    static int   strLen(const char* s);
    static void  intToStr(int num, char* buf);
    static void  floatToStr(float num, char* buf);
    static int   strToInt(const char* s);
    static float strToFloat(const char* s);
    static bool  isValidDate(const char* date);
    static bool  isValidTimeSlot(const char* slot);
    static bool  isValidContact(const char* contact);
    static bool  isValidPassword(const char* password);
    static bool  isPositiveFloat(const char* s);
    static bool  isValidChoice(int choice, int min, int max);
    static void  appendInt(char* buf, int num);
    static void  appendStr(char* buf, const char* s);
};