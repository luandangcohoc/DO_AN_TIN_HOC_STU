#include "Date.h"
#include <cstdio>
#include <ctime>
#include <sstream>

namespace {
// Thuật toán chuyển (năm, tháng, ngày) <-> số ngày (Howard Hinnant), không cần thư viện ngoài.
long daysFromCivil(int y, int m, int d) {
    y -= m <= 2;
    const long era = (y >= 0 ? y : y - 399) / 400;
    const long yoe = y - era * 400;
    const long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    const long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

void civilFromDays(long z, int& y, int& m, int& d) {
    z += 719468;
    const long era = (z >= 0 ? z : z - 146096) / 146097;
    const long doe = z - era * 146097;
    const long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long yy = yoe + era * 400;
    const long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const long mp = (5 * doy + 2) / 153;
    d = static_cast<int>(doy - (153 * mp + 2) / 5 + 1);
    m = static_cast<int>(mp < 10 ? mp + 3 : mp - 9);
    y = static_cast<int>(yy + (m <= 2));
}

bool isLeap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

int daysInMonth(int y, int m) {
    static const int dm[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return (m == 2 && isLeap(y)) ? 29 : dm[m - 1];
}

std::tm localTime(std::time_t t) {
    std::tm tmv{};
#ifdef _WIN32
    localtime_s(&tmv, &t);
#else
    localtime_r(&t, &tmv);
#endif
    return tmv;
}
}  // namespace

Date Date::today() {
    std::tm t = localTime(std::time(nullptr));
    return Date(t.tm_mday, t.tm_mon + 1, t.tm_year + 1900);
}

std::string Date::nowString() {
    std::tm t = localTime(std::time(nullptr));
    char buf[64];
    std::snprintf(buf, sizeof buf, "%02d/%02d/%04d %02d:%02d:%02d", t.tm_mday, t.tm_mon + 1,
                  t.tm_year + 1900, t.tm_hour, t.tm_min, t.tm_sec);
    return buf;
}

bool Date::isValid(int d, int m, int y) {
    if (y < 1900 || y > 2200 || m < 1 || m > 12 || d < 1) return false;
    return d <= daysInMonth(y, m);
}

bool Date::parse(const std::string& s, Date& out) {
    std::string t = s;
    for (char& c : t) {
        if (c == '/') c = ' ';
        else if ((c < '0' || c > '9') && c != ' ') return false;
    }
    std::istringstream iss(t);
    int d, m, y;
    if (!(iss >> d >> m >> y)) return false;
    std::string rest;
    if (iss >> rest) return false;
    if (!isValid(d, m, y)) return false;
    out = Date(d, m, y);
    return true;
}

Date Date::fromDays(long days) {
    int y, m, d;
    civilFromDays(days, y, m, d);
    return Date(d, m, y);
}

long Date::toDays() const { return daysFromCivil(year, month, day); }

std::string Date::toString() const {
    if (isNull()) return "-";
    char buf[16];
    std::snprintf(buf, sizeof buf, "%02d/%02d/%04d", day, month, year);
    return buf;
}

std::string Date::monthKey() const {
    char buf[16];
    std::snprintf(buf, sizeof buf, "%04d-%02d", year, month);
    return buf;
}
