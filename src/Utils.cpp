#include "Utils.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace Utils {

std::string toLower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string trim(const std::string& s) {
    size_t b = 0, e = s.size();
    while (b < e && std::isspace(static_cast<unsigned char>(s[b]))) ++b;
    while (e > b && std::isspace(static_cast<unsigned char>(s[e - 1]))) --e;
    return s.substr(b, e - b);
}

std::string cut(const std::string& s, size_t width) {
    if (s.size() <= width) return s;
    return s.substr(0, width > 2 ? width - 2 : width) + "..";
}

std::string money(long v) {
    std::string s = std::to_string(v < 0 ? -v : v), out;
    int cnt = 0;
    for (int i = static_cast<int>(s.size()) - 1; i >= 0; --i) {
        out.insert(out.begin(), s[i]);
        if (++cnt % 3 == 0 && i > 0) out.insert(out.begin(), ',');
    }
    return v < 0 ? "-" + out : out;
}

bool isDigits(const std::string& s) {
    return !s.empty() && std::all_of(s.begin(), s.end(),
                                     [](unsigned char c) { return std::isdigit(c) != 0; });
}
bool isValidCmnd(const std::string& s) { return isDigits(s) && (s.size() == 9 || s.size() == 12); }
bool isValidPhone(const std::string& s) { return isDigits(s) && s.size() >= 9 && s.size() <= 11; }
bool isValidEmail(const std::string& s) {
    size_t at = s.find('@');
    if (at == std::string::npos || at == 0 || s.find(' ') != std::string::npos) return false;
    size_t dot = s.find('.', at);
    return dot != std::string::npos && dot > at + 1 && dot + 1 < s.size();
}

void setColor(Color c) {
#ifdef _WIN32
    static const WORD map[] = {7, 10, 12, 14, 11};
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), map[c]);
#else
    static const char* map[] = {"\033[0m", "\033[32m", "\033[31m", "\033[33m", "\033[36m"};
    std::cout << map[c];
#endif
}
void resetColor() { setColor(C_DEFAULT); }

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\033[2J\033[H";
#endif
}

void pause() {
    std::cout << "\nNhan Enter de tiep tuc...";
    std::string tmp;
    std::getline(std::cin, tmp);
}

void line(char c, int n) { std::cout << std::string(n, c) << "\n"; }

void title(const std::string& text) {
    setColor(C_CYAN);
    line('=');
    std::cout << "  " << text << "\n";
    line('=');
    resetColor();
}

void ok(const std::string& msg) {
    setColor(C_GREEN);
    std::cout << msg << "\n";
    resetColor();
}
void error(const std::string& msg) {
    setColor(C_RED);
    std::cout << msg << "\n";
    resetColor();
}

std::string readLine(const std::string& prompt, bool allowEmpty) {
    for (;;) {
        std::cout << prompt;
        std::string s;
        if (!std::getline(std::cin, s)) {  // gặp EOF (Ctrl+Z / Ctrl+D) -> thoát an toàn
            std::cout << "\n";
            std::exit(0);
        }
        s = trim(s);
        if (!s.empty() || allowEmpty) return s;
        error("  Khong duoc de trong!");
    }
}

int readInt(const std::string& prompt, int lo, int hi) {
    for (;;) {
        std::string s = readLine(prompt);
        try {
            size_t pos = 0;
            int v = std::stoi(s, &pos);
            if (pos == s.size() && v >= lo && v <= hi) return v;
        } catch (...) {
        }
        error("  Vui long nhap so nguyen trong khoang [" + std::to_string(lo) + ", " +
              std::to_string(hi) + "].");
    }
}

Date readDate(const std::string& prompt, bool emptyMeansToday) {
    for (;;) {
        std::string s = readLine(prompt, emptyMeansToday);
        if (s.empty()) return Date::today();
        Date d;
        if (Date::parse(s, d)) return d;
        error("  Ngay khong hop le. Dinh dang: dd/mm/yyyy");
    }
}

bool confirm(const std::string& prompt) {
    for (;;) {
        std::string s = toLower(readLine(prompt + " (y/n): "));
        if (s == "y" || s == "yes") return true;
        if (s == "n" || s == "no") return false;
    }
}

}  // namespace Utils
