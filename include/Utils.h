#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <iostream>
#include <limits>

using namespace std;

namespace Utils {
    // Input Validation
    int getValidInt(const string& prompt, int minVal, int maxVal);
    float getValidFloat(const string& prompt, float minVal, float maxVal);
    string getValidString(const string& prompt, bool allowEmpty = false);
    char getValidChar(const string& prompt, const string& validChars);

    // Date & UI Utilities
    string getCurrentDate();
    void pausePrompt();
    void printHeader(const string& title);
    void printSeparator(char ch = '=', int len = 65);
}

#endif // UTILS_H
