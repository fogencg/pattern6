#include "Input.h"
#include <iostream>
using namespace std;
int readInt(const string& prompt, int minv, int maxv) {
    while (true) {
        cout << prompt; int value; cin >> value;
        if (cin.good()) {
            cin.ignore(100, '\n');
            if (value >= minv && value <= maxv)return value;
            cout << "значение должно быть от " << minv << " до " << maxv << "\n";
        }
        else {
            cin.clear(); cin.ignore(100, '\n');
            cout << "неправильный ввод данных\n";
        }
    }
}
double readDouble(const string& prompt, double minv, double maxv) {
    while (true) {
        cout << prompt; double value; cin >> value;
        if (cin.good()) {
            cin.ignore(100, '\n');
            if (value >= minv && value <= maxv)return value;
            cout << "значение должно быть от " << minv << " до " << maxv << "\n";
        }
        else {
            cin.clear(); cin.ignore(100, '\n');
            cout << "неправильный ввод данных\n";
        }
    }
}
string readText(const string& prompt) { while (true) { cout << prompt; string s; getline(cin, s); if (s.find_first_not_of(" \t\r\n") != string::npos)return s; cout << "строка не должна быть пустой\n"; } }
string readDate(const string& prompt) {
    while (true) {
        string value = readText(prompt);
        if (value.size() == 10 && value[2] == '.' && value[5] == '.') {
            try {
                int day = stoi(value.substr(0, 2)), month = stoi(value.substr(3, 2)), year = stoi(value.substr(6, 4));
                bool digits = true; for (int i = 0; i < 10; ++i)if (i != 2 && i != 5 && (value[i] < '0' || value[i]>'9'))digits = false;
                int days[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
                if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))days[1] = 29;
                if (digits && year >= 1900 && year <= 2100 && month >= 1 && month <= 12 && day >= 1 && day <= days[month - 1])return value;
            }
            catch (...) {}
        }
        cout << "дата должна существовать и иметь формат дд.мм.гггг\n";
    }
}
bool readYesNo(const string& prompt) { while (true) { string s = readText(prompt); if (s == "да" || s == "д" || s == "1")return true; if (s == "нет" || s == "н" || s == "0")return false; cout << "введите да или нет\n"; } }
