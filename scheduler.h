// scheduler.h
// Calendar built on the interval tree. The tree answers "what overlaps
// [start, end)?" in O(log n + k); the unordered_map lets us go from an
// event id back to its (start, end) so removal by id works.
#pragma once

#include <optional>
#include <unordered_map>
#include <vector>

#include "event.h"
#include "interval.h"

class Scheduler {
private:
    interval tree_;
    std::unordered_map<int, Event> events_; // id -> event

public:
    Scheduler() = default;

    // Scheduler owns a tree that cannot be copied
    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;

    // Ids of every event overlapping [start, end). Back-to-back events
    // (one ends exactly when the other starts) do not conflict.
    std::vector<int> find_conflicts(long long start, long long end) const;

    // Adds the event unless its id is already used, or it conflicts with an
    // existing event. If `conflicts` is non-null it receives the ids of the
    // conflicting events, so the caller can tell the user what is in the way.
    // With force = true, a conflicting event is added anyway (the conflicts
    // are still reported). Returns true if the event was added.
    bool add_event(const Event& e, std::vector<int>* conflicts = nullptr,
                   bool force = false);

    // Removes the event with this id. Returns false if there is none.
    bool remove_event(int id);

    bool has_event(int id) const;
    const Event* get_event(int id) const; // nullptr if missing
    size_t size() const;

    // Earliest start time t in [range_start, range_end - duration] such that
    // [t, t + duration) conflicts with nothing. std::nullopt if there is no
    // gap that large inside the range.
    std::optional<long long> find_free_slot(long long duration,
                                            long long range_start,
                                            long long range_end) const;
};
