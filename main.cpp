#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cctype>
#include <stdexcept>

using namespace std;

// Amallar tarixini faylga saqlash (fstream)
void logToFile(const string& action, const string& detail) {
    ofstream logFile("cybervault_log.txt", ios::app);
    if (logFile.is_open()) {
        logFile << "[" << action << "] " << detail << "\n";
        logFile.close();
    }
}

// 1. Parol mustahkamligini tahlil qilish
void analyzePassword() {
    string password;
    cout << "\nTekshiriladigan parolni kiriting: ";
    cin.ignore();
    getline(cin, password);

    if (password.empty()) {
        throw invalid_argument("Parol bo'sh bo'lishi mumkin emas!");
    }

    bool hasLower = false, hasUpper = false, hasDigit = false, hasSpecial = false;
    for (char c : password) {
        if (islower(static_cast<unsigned char>(c))) hasLower = true;
        else if (isupper(static_cast<unsigned char>(c))) hasUpper = true;
        else if (isdigit(static_cast<unsigned char>(c))) hasDigit = true;
        else hasSpecial = true;
    }

    int poolSize = 0;
    if (hasLower) poolSize += 26;
    if (hasUpper) poolSize += 26;
    if (hasDigit) poolSize += 10;
    if (hasSpecial) poolSize += 32;

    double entropy = password.length() * log2(poolSize > 0 ? poolSize : 1);

    cout << "\n--- TAHLIL NATIJASI ---\n";
    cout << "Uzunligi: " << password.length() << " belgi\n";
    cout << "Kichik harflar: " << (hasLower ? "Bor" : "Yo'q") << "\n";
    cout << "Katta harflar:  " << (hasUpper ? "Bor" : "Yo'q") << "\n";
    cout << "Raqamlar:       " << (hasDigit ? "Bor" : "Yo'q") << "\n";
    cout << "Maxsus belgi:   " << (hasSpecial ? "Bor" : "Yo'q") << "\n";
    cout << "Entropiya:      " << entropy << " bit\n";

    string status;
    if (entropy < 40) status = "ZAIF (oson buziladi)";
    else if (entropy < 65) status = "O'RTACHA";
    else status = "KUCHLI (xavfsiz)";

    cout << "Holati:         " << status << "\n";
    logToFile("PAROL_TAHLILI", "Uzunlik=" + to_string(password.length()) + ", Holat=" + status);
}

// 2. Xavfsiz parol generatsiya qilish
void generatePassword() {
    int length;
    cout << "\nParol uzunligini kiriting (8 - 32): ";
    cin >> length;

    if (cin.fail() || length < 8 || length > 32) {
        cin.clear();
        cin.ignore(1000, '\n');
        throw out_of_range("Uzunlik 8 dan 32 gacha bo'lishi kerak!");
    }

    const string charset =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789"
        "!@#$%^&*()-_=+[]{}";

    string generated = "";
    for (int i = 0; i < length; i++) {
        int idx = rand() % charset.size();
        generated += charset[idx];
    }

    cout << "Yaratilgan xavfsiz parol: " << generated << "\n";
    logToFile("PAROL_GENERATSIYA", "Uzunlik=" + to_string(length));
}

// 3. Sezar shifrlash / deshifrlash va Brute-force tahlil
string caesarTransform(const string& text, int shift, bool decrypt) {
    if (decrypt) shift = 26 - (shift % 26);
    else shift = shift % 26;

    string result = "";
    for (char c : text) {
        if (isalpha(static_cast<unsigned char>(c))) {
            char base = isupper(static_cast<unsigned char>(c)) ? 'A' : 'a';
            result += static_cast<char>((c - base + shift) % 26 + base);
        } else {
            result += c;
        }
    }
    return result;
}

void caesarMenu() {
    int mode, shift;
    string text;
    cout << "\n1. Shifrlash  |  2. Deshifrlash  |  3. Brute-force (barcha 25 kalit)\nTanlang: ";
    cin >> mode;
    cin.ignore();
    cout << "Matnni kiriting: ";
    getline(cin, text);

    if (mode == 1 || mode == 2) {
        cout << "Siljish kalitini kiriting (1-25): ";
        cin >> shift;
        string res = caesarTransform(text, shift, mode == 2);
        cout << "Natija: " << res << "\n";
        logToFile("SEZAR", "Rejim=" + to_string(mode) + ", Kalit=" + to_string(shift));
    } else if (mode == 3) {
        cout << "\n--- BRUTE-FORCE NATIJALARI ---\n";
        for (int k = 1; k <= 25; k++) {
            cout << "Kalit [" << k << "]: " << caesarTransform(text, k, true) << "\n";
        }
        logToFile("SEZAR_BRUTEFORCE", "25 ta variant tekshirildi");
    } else {
        throw invalid_argument("Noto'g'ri rejim tanlandi!");
    }
}

// 4. Vijener shifrlash / deshifrlash
void vigenereMenu() {
    int mode;
    string text, key;
    cout << "\n1. Shifrlash  |  2. Deshifrlash\nTanlang: ";
    cin >> mode;
    cin.ignore();
    cout << "Matnni kiriting: ";
    getline(cin, text);
    cout << "Kalit so'zni kiriting (faqat harflar): ";
    getline(cin, key);

    if (key.empty()) {
        throw invalid_argument("Kalit so'z bo'sh bo'lmasligi kerak!");
    }

    string result = "";
    int keyIdx = 0;
    for (char c : text) {
        if (isalpha(static_cast<unsigned char>(c))) {
            char base = isupper(static_cast<unsigned char>(c)) ? 'A' : 'a';
            char kChar = toupper(static_cast<unsigned char>(key[keyIdx % key.length()]));
            int shift = kChar - 'A';
            if (mode == 2) shift = 26 - shift;
            result += static_cast<char>((c - base + shift) % 26 + base);
            keyIdx++;
        } else {
            result += c;
        }
    }

    cout << "Natija: " << result << "\n";
    logToFile("VIJENER", "Rejim=" + to_string(mode) + ", Kalit=" + key);
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    vector<string> menuItems = {
        "1. Parol mustahkamligini tahlil qilish",
        "2. Xavfsiz parol generatsiya qilish",
        "3. Sezar shifrlash / Deshifrlash / Brute-force",
        "4. Vijener shifrlash / Deshifrlash",
        "0. Chiqish"
    };

    int choice;
    while (true) {
        cout << "\n=========================================\n";
        cout << "  CYBERVAULT - Kiberxavfsizlik Laboratoriyasi\n";
        cout << "=========================================\n";
        for (const string& item : menuItems) {
            cout << item << "\n";
        }
        cout << "Bo'limni tanlang: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Dastur yakunlandi. Barcha loglar cybervault_log.txt fayliga saqlandi.\n";
            break;
        }

        try {
            switch (choice) {
                case 1: analyzePassword(); break;
                case 2: generatePassword(); break;
                case 3: caesarMenu(); break;
                case 4: vigenereMenu(); break;
                default: cout << "Noto'g'ri tanlov! Qayta urinib ko'ring.\n";
            }
        } catch (const exception& e) {
            cout << "[XATOLIK]: " << e.what() << "\n";
        }
    }
    return 0;
}