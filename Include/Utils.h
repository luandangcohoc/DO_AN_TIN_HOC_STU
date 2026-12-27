#pragma once
// Utils.h - Các hàm tiện ích: chuỗi, kiểm tra dữ liệu nhập, màu console, nhập liệu an toàn.
#include <string>
#include "Date.h"

namespace Utils {

// ---- Chuỗi ----
std::string toLower(std::string s);
std::string trim(const std::string& s);
std::string cut(const std::string& s, size_t width);       // cắt chuỗi dài hơn width
std::string money(long value);                              // 12000 -> "12,000"

// ---- Kiểm tra dữ liệu ----
bool isDigits(const std::string& s);
bool isValidCmnd(const std::string& s);                     // 9 hoặc 12 chữ số
bool isValidEmail(const std::string& s);
bool isValidPhone(const std::string& s);                    // 9-11 chữ số

// ---- Console ----
enum Color { C_DEFAULT = 0, C_GREEN, C_RED, C_YELLOW, C_CYAN };
void setColor(Color c);
void resetColor();
void clearScreen();
void pause();
void title(const std::string& text);                        // in tiêu đề khung
void line(char c = '-', int n = 100);
void ok(const std::string& msg);                            // in xanh
void error(const std::string& msg);                         // in đỏ

// ---- Nhập liệu (lặp lại đến khi hợp lệ) ----
std::string readLine(const std::string& prompt, bool allowEmpty = false);
int readInt(const std::string& prompt, int lo, int hi);
Date readDate(const std::string& prompt, bool emptyMeansToday = true);
bool confirm(const std::string& prompt);                    // hỏi y/n

}  // namespace Utils
