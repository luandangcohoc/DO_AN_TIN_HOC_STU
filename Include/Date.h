#pragma once
// Date.h - Kiểu ngày tháng đơn giản, hỗ trợ cộng/trừ ngày (dùng để tính hạn trả, tiền phạt).
#include <string>

struct Date {
    int day = 0, month = 0, year = 0;

    Date() = default;
    Date(int d, int m, int y) : day(d), month(m), year(y) {}

    bool isNull() const { return year == 0; }

    static Date today();
    static std::string nowString();                       // "dd/mm/yyyy HH:MM:SS" (ghi log)
    static bool isValid(int d, int m, int y);
    static bool parse(const std::string& s, Date& out);   // "dd/mm/yyyy"
    static Date fromDays(long days);                      // số ngày kể từ 1/1/1970 -> Date

    long toDays() const;                                  // Date -> số ngày kể từ 1/1/1970
    Date addDays(int n) const { return fromDays(toDays() + n); }
    std::string toString() const;                         // "dd/mm/yyyy" hoặc "-" nếu rỗng
    std::string monthKey() const;                         // "yyyy-mm" (dùng thống kê theo tháng)
};

// Số ngày từ a đến b (dương nếu b sau a)
inline long daysBetween(const Date& a, const Date& b) { return b.toDays() - a.toDays(); }
