#pragma once
#include <string>
#include "Date.h"

namespace Utils {


std::string toLower(std::string s);
std::string trim(const std::string& s);
std::string cut(const std::string& s, size_t width);   
std::string money(long value);                          


bool isDigits(const std::string& s);
bool isValidCmnd(const std::string& s);                 
bool isValidEmail(const std::string& s);
bool isValidPhone(const std::string& s);                 


enum Color { C_DEFAULT = 0, C_GREEN, C_RED, C_YELLOW, C_CYAN };
void setColor(Color c);
void resetColor();
void clearScreen();
void pause();
void title(const std::string& text);                     
void line(char c = '-', int n = 100);
void ok(const std::string& msg);                        
void error(const std::string& msg);                   
std::string readLine(const std::string& prompt, bool allowEmpty = false);
int readInt(const std::string& prompt, int lo, int hi);
Date readDate(const std::string& prompt, bool emptyMeansToday = true);
bool confirm(const std::string& prompt);                    // hỏi y/n

}  // namespace Utils
