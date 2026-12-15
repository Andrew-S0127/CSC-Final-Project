// event.h
// A proposed/scheduled event: a start time, an end time, and an id.
// start and end are Unix epoch values (UTC), so day/month/year are
// included automatically and every comparison is a single-number comparison.
// The constructor throws if the event would have zero or negative length
// (start >= end). Intervals are half-open [start, end), so back-to-back
// events (10:00-11:00 then 11:00-12:00) do NOT conflict.
#pragma once

#include <stdexcept>

class Event {
private:
    long long start;
    long long end;
    int id;

public:
    Event(long long start, long long end, int id) : start(start), end(end), id(id) {
        if (start >= end) {
            throw std::invalid_argument("Event must have start < end");
        }
    }

    long long get_start() const { return start; }
    long long get_end() const { return end; }
    int get_id() const { return id; }

    // Half-open intervals [start, end): touching endpoints don't conflict
    bool overlaps(const Event& other) const {
        return start < other.end && other.start < end;
    }

    // Overload for querying with a raw interval
    bool overlaps(long long s, long long e) const {
        return start < e && s < end;
    }
};
