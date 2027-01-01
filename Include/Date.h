#pragma once

#include <string>

struct Date {
    int day = 0, month = 0, year = 0;

    Date() = default;
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    bool isNull() const { return year == 0; }

    static Date today();
    static std::string nowString();                      
    static bool isValid(int d, int m, int y);
    static bool parse(const std::string& s, Date& out);   
    static Date fromDays(long days);                      

    long toDays() const;                                  
    Date addDays(int n) const { return fromDays(toDays() + n); }
    std::string toString() const;                         
    std::string monthKey() const;                        
};


inline long daysBetween(const Date& a, const Date& b) { return b.toDays() - a.toDays(); }
