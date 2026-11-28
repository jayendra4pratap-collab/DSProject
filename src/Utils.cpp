#include "Utils.h"
#include <ctime>
#include <iomanip>
#include <sstream>
#include <cstdlib>

using namespace std;

namespace Utils {

    int getValidInt(const string& prompt, int minVal, int maxVal) {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                if (val >= minVal && val <= maxVal) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    return val;
                } else {
                    cout << "[!] Please enter a number between " << minVal << " and " << maxVal << ".\n";
                }
            } else {
                if (cin.eof()) {
                    cout << "\n[!] End of input reached. Exiting...\n";
                    exit(0);
                }
                cout << "[!] Invalid input. Please enter a valid integer.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    float getValidFloat(const string& prompt, float minVal, float maxVal) {
        float val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                if (val >= minVal && val <= maxVal) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    return val;
                } else {
                    cout << "[!] Please enter a value between " << minVal << " and " << maxVal << ".\n";
                }
            } else {
                if (cin.eof()) {
                    cout << "\n[!] End of input reached. Exiting...\n";
                    exit(0);
                }
                cout << "[!] Invalid input. Please enter a valid number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    string getValidString(const string& prompt, bool allowEmpty) {
        string val;
        while (true) {
            cout << prompt;
            if (!getline(cin, val)) {
                if (cin.eof()) {
                    cout << "\n[!] End of input reached. Exiting...\n";
                    exit(0);
                }
            }

            size_t first = val.find_first_not_of(" \t\r\n");
            if (first == string::npos) {
                if (allowEmpty) return "";
                cout << "[!] Input cannot be empty. Please try again.\n";
                continue;
            }
            size_t last = val.find_last_not_of(" \t\r\n");
            return val.substr(first, (last - first + 1));
        }
    }

    char getValidChar(const string& prompt, const string& validChars) {
        while (true) {
            cout << prompt;
            string line;
            if (!getline(cin, line)) {
                if (cin.eof()) {
                    cout << "\n[!] End of input reached. Exiting...\n";
                    exit(0);
                }
            }
            if (!line.empty()) {
                char ch = line[0];
                for (char valid : validChars) {
                    if (ch == valid || tolower(ch) == tolower(valid)) {
                        return ch;
                    }
                }
            }
            cout << "[!] Invalid choice. Allowed: [" << validChars << "]. Try again.\n";
        }
    }

    string getCurrentDate() {
        time_t t = time(nullptr);
        tm* now = localtime(&t);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d", now);
        return string(buf);
    }

    void pausePrompt() {
        cout << "\nPress Enter to continue...";
        if (cin.eof()) return;
        string dummy;
        getline(cin, dummy);
    }

    void printHeader(const string& title) {
        cout << "\n=======================================================\n";
        cout << "  " << title << "\n";
        cout << "=======================================================\n";
    }

    void printSeparator(char ch, int len) {
        for (int i = 0; i < len; i++) {
            cout << ch;
        }
        cout << "\n";
    }
}
