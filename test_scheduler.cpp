#include "scheduler.h"
#include "brute_force.h"

#include <algorithm>
#include <iostream>
#include <random>

static int failures = 0;

#define CHECK(cond, msg)                                              \
    do {                                                              \
        if (!(cond)) {                                                \
            ++failures;                                               \
            std::cout << "FAIL: " << msg << "  (line " << __LINE__    \
                      << ")" << std::endl;                            \
        }                                                             \
    } while (0)

static std::vector<int> sorted(std::vector<int> v) {
    std::sort(v.begin(), v.end());
    return v;
}

int main() {

    // ---------- Part 1: basic behavior ----------
    {
        Scheduler s;
        std::vector<int> why;

        CHECK(s.add_event(Event(1000, 2000, 1), &why), "first event added");
        CHECK(why.empty(), "no conflicts reported for first event");

        // overlapping event is rejected and the blocker is reported
        CHECK(!s.add_event(Event(1500, 2500, 2), &why), "overlap rejected");
        CHECK(why.size() == 1 && why[0] == 1, "blocker id reported");
        CHECK(!s.has_event(2), "rejected event not stored");

        // back-to-back is allowed
        CHECK(s.add_event(Event(2000, 3000, 3)), "touching end is allowed");
        CHECK(s.add_event(Event(0, 1000, 4)),    "touching start is allowed");

        // duplicate id is rejected even if the slot is free
        CHECK(!s.add_event(Event(5000, 6000, 3)), "duplicate id rejected");

        // force adds a double-booking but still reports it
        CHECK(s.add_event(Event(1000, 2000, 5), &why, true), "force adds conflicting event");
        CHECK(why.size() == 1 && why[0] == 1, "force still reports conflict");
        CHECK(sorted(s.find_conflicts(1200, 1300)) == (std::vector<int>{1, 5}),
              "both double-booked events found");

        // remove one of the double-booked pair
        CHECK(s.remove_event(1), "remove existing");
        CHECK(!s.remove_event(1), "remove missing returns false");
        CHECK(sorted(s.find_conflicts(1200, 1300)) == (std::vector<int>{5}),
              "other double-booked event remains");
        CHECK(s.size() == 3, "size after operations");

        // a removed slot can be booked again
        CHECK(s.add_event(Event(1000, 2000, 6)) == false, "slot still held by event 5");
        CHECK(s.remove_event(5), "remove event 5");
        CHECK(s.add_event(Event(1000, 2000, 6)), "slot free after removal");

        // degenerate query
        CHECK(s.find_conflicts(10, 10).empty(), "empty query interval has no conflicts");
    }
    std::cout << "Basic scheduler tests done\n\n";

    // ---------- Part 2: find_free_slot examples ----------
    {
        Scheduler s;
        s.add_event(Event(100, 200, 1));
        s.add_event(Event(200, 300, 2));
        s.add_event(Event(350, 400, 3));

        CHECK(s.find_free_slot(50, 0, 1000)   == 0,   "free before first event");
        CHECK(s.find_free_slot(50, 100, 1000) == 300, "skips chained back-to-back events");
        CHECK(s.find_free_slot(60, 100, 1000) == 400, "gap of 50 too small for 60");
        CHECK(s.find_free_slot(50, 150, 1000) == 300, "range starting mid-event");
        CHECK(!s.find_free_slot(50, 100, 340).has_value(), "no room before range end");
        CHECK(s.find_free_slot(40, 100, 340) == 300, "exact fit before range end");
        CHECK(!s.find_free_slot(0, 0, 100).has_value(), "zero duration rejected");

        Scheduler empty;
        CHECK(empty.find_free_slot(10, 5, 100) == 5, "empty calendar: first moment");
    }
    std::cout << "find_free_slot examples done\n\n";

    // ---------- Part 3: randomized differential test vs brute force ----------
    for (long long RANGE : {3000LL, 200000LL}) {
        const long long BASE = 1700000000000LL;
        std::mt19937_64 rng(777);
        auto rnd = [&](long long lo, long long hi) {
            return std::uniform_int_distribution<long long>(lo, hi)(rng);
        };

        Scheduler sched;
        BruteForceCalendar brute;
        std::vector<Event> live;
        int next_id = 1;
        long long accepted = 0, rejected = 0, slot_checks = 0;

        for (int step = 0; step < 20000 && failures < 10; ++step) {
            int op = (int)rnd(0, 99);

            if (op < 40) {
                long long s = BASE + rnd(0, RANGE);
                long long e = s + rnd(1, 150);
                Event ev(s, e, next_id++);

                std::vector<int> expected;
                for (const Event& x : brute.find_conflicts(s, e)) expected.push_back(x.get_id());
                std::sort(expected.begin(), expected.end());

                std::vector<int> got;
                bool ok = sched.add_event(ev, &got);
                std::sort(got.begin(), got.end());

                CHECK(ok == expected.empty(), "add_event accept/reject matches brute force");
                CHECK(got == expected, "reported blockers match brute force");
                if (ok) {
                    brute.add(ev);
                    live.push_back(ev);
                    ++accepted;
                } else {
                    ++rejected;
                }
            }
            else if (op < 65) {
                if (!live.empty()) {
                    size_t i = (size_t)rnd(0, (long long)live.size() - 1);
                    int id = live[i].get_id();
                    CHECK(sched.remove_event(id), "remove live event");
                    brute.remove(id);
                    live[i] = live.back();
                    live.pop_back();
                }
            }
            else if (op < 85) {
                long long s = BASE + rnd(0, RANGE);
                long long e = s + rnd(1, 300);
                std::vector<int> expected;
                for (const Event& x : brute.find_conflicts(s, e)) expected.push_back(x.get_id());
                std::sort(expected.begin(), expected.end());
                CHECK(sorted(sched.find_conflicts(s, e)) == expected,
                      "find_conflicts matches brute force");
            }
            else {
                // find_free_slot: compare against brute-force earliest start.
                // The earliest feasible start is range_start or the end of some event.
                long long dur = rnd(1, 120);
                long long rs = BASE + rnd(0, RANGE);
                long long re = rs + rnd(dur, 2000);

                std::vector<long long> cands{rs};
                for (const Event& x : live) {
                    if (x.get_end() > rs) cands.push_back(x.get_end());
                }
                std::sort(cands.begin(), cands.end());

                std::optional<long long> expected;
                for (long long t : cands) {
                    if (t + dur > re) break;
                    if (brute.find_conflicts(t, t + dur).empty()) { expected = t; break; }
                }

                std::optional<long long> got = sched.find_free_slot(dur, rs, re);
                CHECK(got == expected, "find_free_slot matches brute-force earliest slot");
                ++slot_checks;
            }
        }
        CHECK(sched.size() == live.size(), "size matches live count");

        std::cout << "Differential test (range " << RANGE << "): " << accepted
                  << " accepted, " << rejected << " rejected, " << slot_checks
                  << " free-slot checks, " << live.size() << " events at end\n\n";
    }

    if (failures == 0) {
        std::cout << "ALL SCHEDULER TESTS PASSED" << std::endl;
        return 0;
    }
    std::cout << failures << " FAILURE(S)" << std::endl;
    return 1;
}
