// brute_force.h
#pragma once
#include <vector>
#include "event.h"

class BruteForceCalendar {
    std::vector<Event> events;
public:
    void add(const Event& e) { events.push_back(e); }

    void remove(int id) {
        for (size_t i = 0; i < events.size(); ++i) {
            if (events[i].get_id() == id) {
                events.erase(events.begin() + i);
                return;
            }
        }
    }

    std::vector<Event> find_conflicts(long long s, long long e) const {
        std::vector<Event> result;
        for (const Event& ev : events) {
            if (ev.overlaps(s, e)) result.push_back(ev);
        }
        return result;
    }
};
