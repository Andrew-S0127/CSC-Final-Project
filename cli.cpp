// cli.cpp
// Terminal front end for the Scheduler. Each command is parsed here and
// passed to a Scheduler member function; the tree code does all the work.
//
// Build:  g++ -std=c++17 -O2 cli.cpp scheduler.cpp interval.cpp -o calendar
// Run:    ./calendar              (interactive)
//         ./calendar < demo.txt   (run a script of commands)
//
// All times are UTC, entered as YYYY-MM-DD HH:MM.

#include <algorithm>
#include <chrono>
#include <climits>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "date_utils.h"
#include "scheduler.h"

using Clock = std::chrono::steady_clock;

static double micros_since(Clock::time_point t0) {
    return std::chrono::duration<double, std::micro>(Clock::now() - t0).count();
}

static void print_help() {
    std::cout <<
        "Commands (times are UTC, dates YYYY-MM-DD, times HH:MM):\n"
        "  add <id> <date> <start> [<date>] <end> [force]\n"
        "        add an event; rejected if it overlaps another unless 'force'\n"
        "        e.g. add 1 2026-12-16 09:00 10:00\n"
        "             add 2 2026-12-16 23:00 2026-12-17 01:00\n"
        "  remove <id>                         remove an event\n"
        "  conflicts <date> <start> [<date>] <end>\n"
        "                                      list events overlapping a time range\n"
        "  free <minutes> <date> <start> [<date>] <end>\n"
        "                                      earliest free slot of that length\n"
        "  list [<date>]                       list all events, or one day's events\n"
        "  gen <n> [force]                     add n random events during 2027\n"
        "  count                               number of events stored\n"
        "  help                                show this message\n"
        "  quit                                exit\n";
}

static void print_event(const Event& e) {
    std::cout << "  #" << e.get_id() << "  "
              << date_utils::to_string(e.get_start()) << "  ->  "
              << date_utils::to_string(e.get_end()) << "\n";
}

// Prints events by id, sorted by start time, showing at most `limit`.
static void print_events(const Scheduler& s, std::vector<int> ids, size_t limit = 50) {
    std::sort(ids.begin(), ids.end(), [&](int a, int b) {
        const Event* ea = s.get_event(a);
        const Event* eb = s.get_event(b);
        if (ea->get_start() != eb->get_start()) return ea->get_start() < eb->get_start();
        return a < b;
    });
    for (size_t i = 0; i < ids.size() && i < limit; ++i) {
        print_event(*s.get_event(ids[i]));
    }
    if (ids.size() > limit) {
        std::cout << "  ... and " << (ids.size() - limit) << " more\n";
    }
}

// Reads "<date> <start> [<date>] <end>" from tokens starting at index i.
// The second date is optional: if the token after the start time contains
// a '-', it is a date; otherwise it is the end time on the same day.
// On success advances i past what it read.
static bool parse_range(const std::vector<std::string>& tok, size_t& i,
                        long long& start, long long& end) {
    // need at least <date> <start> <end>
    if (i + 3 > tok.size()) return false;

    const std::string& d1 = tok[i];
    const std::string& t1 = tok[i + 1];
    std::string d2 = d1, t2;

    if (tok[i + 2].find('-') != std::string::npos) {
        if (i + 3 >= tok.size()) return false;
        d2 = tok[i + 2];
        t2 = tok[i + 3];
        i += 4;
    } else {
        t2 = tok[i + 2];
        i += 3;
    }

    if (!date_utils::to_epoch(d1, t1, start)) return false;
    if (!date_utils::to_epoch(d2, t2, end)) return false;
    return true;
}

static bool parse_int(const std::string& s, long long& out) {
    try {
        size_t pos = 0;
        out = std::stoll(s, &pos);
        return pos == s.size();
    } catch (...) {
        return false;
    }
}

int main() {
    Scheduler sched;
    int next_gen_id = 1; // ids used by 'gen', kept above any id seen so far

    std::cout << "Interval tree calendar. Type 'help' for commands.\n";

    std::string line;
    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, line)) break;

        std::istringstream in(line);
        std::vector<std::string> tok;
        for (std::string w; in >> w;) tok.push_back(w);
        if (tok.empty() || tok[0][0] == '#') continue; // blank line or comment

        const std::string& cmd = tok[0];

        if (cmd == "quit" || cmd == "exit") {
            break;
        }
        else if (cmd == "help") {
            print_help();
        }
        else if (cmd == "count") {
            std::cout << sched.size() << " events\n";
        }
        else if (cmd == "add") {
            long long id, start, end;
            size_t i = 2;
            if (tok.size() < 5 || !parse_int(tok[1], id) || !parse_range(tok, i, start, end)) {
                std::cout << "Usage: add <id> <date> <start> [<date>] <end> [force]\n";
                continue;
            }
            bool force = (i < tok.size() && tok[i] == "force");
            if (id < INT_MIN || id > INT_MAX) {
                std::cout << "Id out of range\n";
                continue;
            }
            if (start >= end) {
                std::cout << "End must be after start\n";
                continue;
            }
            if (sched.has_event((int)id)) {
                std::cout << "Id " << id << " is already used\n";
                continue;
            }

            std::vector<int> blockers;
            auto t0 = Clock::now();
            bool added = sched.add_event(Event(start, end, (int)id), &blockers, force);
            double us = micros_since(t0);

            if (added && blockers.empty()) {
                std::cout << "Added event " << id << "\n";
            } else if (added) {
                std::cout << "Added event " << id << " (forced) despite "
                          << blockers.size() << " conflict(s):\n";
                print_events(sched, blockers);
            } else {
                std::cout << "Rejected: conflicts with " << blockers.size() << " event(s):\n";
                print_events(sched, blockers);
            }
            std::cout << "(checked against " << sched.size() - (added ? 1 : 0)
                      << " events in " << us << " us)\n";

            if (id >= next_gen_id) next_gen_id = (int)id + 1;
        }
        else if (cmd == "remove") {
            long long id;
            if (tok.size() != 2 || !parse_int(tok[1], id) || id < INT_MIN || id > INT_MAX) {
                std::cout << "Usage: remove <id>\n";
                continue;
            }
            if (sched.remove_event((int)id)) {
                std::cout << "Removed event " << id << "\n";
            } else {
                std::cout << "No event with id " << id << "\n";
            }
        }
        else if (cmd == "conflicts") {
            long long start, end;
            size_t i = 1;
            if (tok.size() < 4 || !parse_range(tok, i, start, end) || start >= end) {
                std::cout << "Usage: conflicts <date> <start> [<date>] <end>\n";
                continue;
            }
            auto t0 = Clock::now();
            std::vector<int> ids = sched.find_conflicts(start, end);
            double us = micros_since(t0);

            if (ids.empty()) {
                std::cout << "No conflicts\n";
            } else {
                std::cout << ids.size() << " conflicting event(s):\n";
                print_events(sched, ids);
            }
            std::cout << "(searched " << sched.size() << " events in " << us << " us)\n";
        }
        else if (cmd == "free") {
            long long minutes, start, end;
            size_t i = 2;
            if (tok.size() < 5 || !parse_int(tok[1], minutes) || minutes <= 0 ||
                !parse_range(tok, i, start, end) || start >= end) {
                std::cout << "Usage: free <minutes> <date> <start> [<date>] <end>\n";
                continue;
            }
            auto t0 = Clock::now();
            std::optional<long long> slot = sched.find_free_slot(minutes * 60, start, end);
            double us = micros_since(t0);

            if (slot) {
                std::cout << "Earliest " << minutes << "-minute slot: "
                          << date_utils::to_string(*slot) << " -> "
                          << date_utils::to_string(*slot + minutes * 60) << "\n";
            } else {
                std::cout << "No free " << minutes << "-minute slot in that range\n";
            }
            std::cout << "(" << us << " us)\n";
        }
        else if (cmd == "list") {
            std::vector<int> ids;
            if (tok.size() == 1) {
                // every event overlaps the whole number line
                ids = sched.find_conflicts(LLONG_MIN, LLONG_MAX);
            } else {
                long long day;
                if (tok.size() != 2 || !date_utils::date_to_epoch(tok[1], day)) {
                    std::cout << "Usage: list [<date>]\n";
                    continue;
                }
                ids = sched.find_conflicts(day, day + 86400);
            }
            if (ids.empty()) {
                std::cout << "No events\n";
            } else {
                std::cout << ids.size() << " event(s):\n";
                print_events(sched, ids);
            }
        }
        else if (cmd == "gen") {
            long long n;
            if (tok.size() < 2 || !parse_int(tok[1], n) || n <= 0 || n > 10000000) {
                std::cout << "Usage: gen <n> [force]\n";
                continue;
            }
            bool force = (tok.size() > 2 && tok[2] == "force");

            // Random working-hours events during 2027: start on a 15-minute
            // grid between 08:00 and 17:45, lasting 15 to 120 minutes.
            long long year_start;
            date_utils::date_to_epoch("2027-01-01", year_start);
            std::mt19937_64 rng(42 + sched.size());
            std::uniform_int_distribution<int> day_d(0, 364);
            std::uniform_int_distribution<int> slot_d(8 * 4, 17 * 4 + 3);
            std::uniform_int_distribution<int> len_d(1, 8);

            long long added = 0, rejected = 0;
            auto t0 = Clock::now();
            for (long long k = 0; k < n; ++k) {
                long long s = year_start + day_d(rng) * 86400LL + slot_d(rng) * 900LL;
                long long e = s + len_d(rng) * 900LL;
                if (sched.add_event(Event(s, e, next_gen_id++), nullptr, force)) ++added;
                else ++rejected;
            }
            double ms = micros_since(t0) / 1000.0;

            std::cout << "Tried " << n << " events: " << added << " added, " << rejected
                      << " rejected as conflicts, in " << ms << " ms\n"
                      << "Calendar now holds " << sched.size() << " events\n";
        }
        else {
            std::cout << "Unknown command '" << cmd << "'. Type 'help'.\n";
        }
    }

    return 0;
}
