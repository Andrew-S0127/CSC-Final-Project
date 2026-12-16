// date_utils.h
// Converts between "YYYY-MM-DD HH:MM" text and Unix epoch seconds (UTC).
//
// Uses Howard Hinnant's days_from_civil / civil_from_days algorithms, which
// are plain integer math: no time zone database, no daylight saving, and no
// platform-specific functions like timegm. All times are treated as UTC.
#pragma once

#include <cstdio>
#include <string>

namespace date_utils {

inline bool is_leap(long long y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

inline int days_in_month(long long y, int m) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m == 2 && is_leap(y)) return 29;
    return days[m - 1];
}

// Days since 1970-01-01 for a calendar date (proleptic Gregorian).
inline long long days_from_civil(long long y, int m, int d) {
    y -= (m <= 2);
    const long long era = (y >= 0 ? y : y - 399) / 400;
    const long long yoe = y - era * 400;                          // [0, 399]
    const long long mp  = (m > 2) ? m - 3 : m + 9;                // March = 0
    const long long doy = (153 * mp + 2) / 5 + d - 1;             // [0, 365]
    const long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;  // [0, 146096]
    return era * 146097 + doe - 719468;
}

// Inverse of days_from_civil.
inline void civil_from_days(long long z, long long& y, int& m, int& d) {
    z += 719468;
    const long long era = (z >= 0 ? z : z - 146096) / 146097;
    const long long doe = z - era * 146097;
    const long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const long long mp  = (5 * doy + 2) / 153;
    d = (int)(doy - (153 * mp + 2) / 5 + 1);
    m = (int)(mp < 10 ? mp + 3 : mp - 9);
    y = yoe + era * 400 + (m <= 2);
}

// Floor division, so times before 1970 convert correctly.
inline long long floor_div(long long a, long long b) {
    long long q = a / b;
    if ((a % b != 0) && ((a < 0) != (b < 0))) --q;
    return q;
}

// Parses "YYYY-MM-DD". Returns false on bad format or impossible date.
inline bool parse_date(const std::string& s, long long& y, int& m, int& d) {
    int yy = 0, consumed = 0;
    if (std::sscanf(s.c_str(), "%d-%d-%d%n", &yy, &m, &d, &consumed) != 3) return false;
    if (consumed != (int)s.size()) return false;
    if (m < 1 || m > 12) return false;
    if (d < 1 || d > days_in_month(yy, m)) return false;
    y = yy;
    return true;
}

// Parses "HH:MM" (24-hour). "24:00" is accepted as the end of the day.
inline bool parse_time(const std::string& s, int& h, int& min) {
    int consumed = 0;
    if (std::sscanf(s.c_str(), "%d:%d%n", &h, &min, &consumed) != 2) return false;
    if (consumed != (int)s.size()) return false;
    if (h == 24 && min == 0) return true;
    return h >= 0 && h <= 23 && min >= 0 && min <= 59;
}

// "2026-12-16" + "09:00" -> epoch seconds (UTC).
inline bool to_epoch(const std::string& date, const std::string& time, long long& out) {
    long long y;
    int m, d, h, min;
    if (!parse_date(date, y, m, d) || !parse_time(time, h, min)) return false;
    out = days_from_civil(y, m, d) * 86400LL + h * 3600LL + min * 60LL;
    return true;
}

// Midnight at the start of a date, in epoch seconds.
inline bool date_to_epoch(const std::string& date, long long& out) {
    return to_epoch(date, "00:00", out);
}

// epoch seconds -> "YYYY-MM-DD HH:MM" (UTC).
inline std::string to_string(long long epoch) {
    long long days = floor_div(epoch, 86400);
    long long secs = epoch - days * 86400;  // [0, 86399]
    long long y;
    int m, d;
    civil_from_days(days, y, m, d);
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%04lld-%02d-%02d %02d:%02d",
                  y, m, d, (int)(secs / 3600), (int)((secs % 3600) / 60));
    return buf;
}

} // namespace date_utils
