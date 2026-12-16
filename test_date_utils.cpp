// Checks date_utils against known epoch values and round-trips.
#include <iostream>
#include "date_utils.h"

static int failures = 0;
#define CHECK(c, m) do { if (!(c)) { ++failures; std::cout << "FAIL: " << m << "\n"; } } while (0)

int main() {
    long long t;

    // reference values from `date -u -d '...' +%s`
    CHECK(date_utils::to_epoch("1970-01-01", "00:00", t) && t == 0, "epoch zero");
    CHECK(date_utils::to_epoch("2026-12-16", "09:00", t) && t == 1797411600LL, "2026-12-16 09:00");
    CHECK(date_utils::to_epoch("2024-02-29", "23:59", t) && t == 1709251140LL, "leap day");
    CHECK(date_utils::to_epoch("1969-12-31", "23:00", t) && t == -3600LL, "before 1970");

    CHECK(date_utils::to_string(1797411600LL) == "2026-12-16 09:00", "format");
    CHECK(date_utils::to_string(-3600LL) == "1969-12-31 23:00", "format before 1970");

    // invalid input
    CHECK(!date_utils::to_epoch("2025-02-29", "10:00", t), "Feb 29 in non-leap year");
    CHECK(!date_utils::to_epoch("2026-13-01", "10:00", t), "month 13");
    CHECK(!date_utils::to_epoch("2026-04-31", "10:00", t), "April 31");
    CHECK(!date_utils::to_epoch("2026-12-16", "25:00", t), "hour 25");
    CHECK(!date_utils::to_epoch("2026-12-16", "10:60", t), "minute 60");
    CHECK(!date_utils::to_epoch("2026-12-16x", "10:00", t), "trailing junk in date");
    CHECK(!date_utils::to_epoch("2026-12-16", "9", t), "time without minutes");
    CHECK(date_utils::to_epoch("2026-12-16", "24:00", t), "24:00 accepted");

    // round trip every minute-aligned... every hour over 1900-2100
    long long start, stop;
    date_utils::to_epoch("1900-01-01", "00:00", start);
    date_utils::to_epoch("2100-12-31", "23:00", stop);
    for (long long x = start; x <= stop && failures < 5; x += 3600 * 7 + 60 * 13) {
        std::string s = date_utils::to_string(x);
        long long back;
        bool ok = date_utils::to_epoch(s.substr(0, 10), s.substr(11, 5), back);
        if (!ok || back != x) {
            CHECK(false, "round trip failed for " << x << " (" << s << ")");
        }
    }

    std::cout << (failures == 0 ? "ALL DATE TESTS PASSED" : "DATE TESTS FAILED") << "\n";
    return failures == 0 ? 0 : 1;
}
