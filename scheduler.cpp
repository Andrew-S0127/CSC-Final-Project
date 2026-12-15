#include "scheduler.h"

#include <algorithm>

std::vector<int> Scheduler::find_conflicts(long long start, long long end) const {
    if (start >= end) {
        return {};
    }
    return tree_.find_all_conflicts(start, end);
}

bool Scheduler::add_event(const Event& e, std::vector<int>* conflicts, bool force) {
    // ids must be unique: remove_event(id) depends on it
    if (events_.count(e.get_id()) != 0) {
        return false;
    }

    std::vector<int> hits = find_conflicts(e.get_start(), e.get_end());
    if (conflicts != nullptr) {
        *conflicts = hits;
    }
    if (!hits.empty() && !force) {
        return false;
    }

    tree_.insert(e.get_start(), e.get_end(), e.get_id());
    events_.emplace(e.get_id(), e);
    return true;
}

bool Scheduler::remove_event(int id) {
    auto it = events_.find(id);
    if (it == events_.end()) {
        return false;
    }
    // the tree key is (start, end, id), so the map supplies start and end
    tree_.remove(it->second.get_start(), it->second.get_end(), id);
    events_.erase(it);
    return true;
}

bool Scheduler::has_event(int id) const {
    return events_.count(id) != 0;
}

const Event* Scheduler::get_event(int id) const {
    auto it = events_.find(id);
    return it == events_.end() ? nullptr : &it->second;
}

size_t Scheduler::size() const {
    return events_.size();
}

std::optional<long long> Scheduler::find_free_slot(long long duration,
                                                   long long range_start,
                                                   long long range_end) const {
    if (duration <= 0) {
        return std::nullopt;
    }

    // Try the earliest start. If something is in the way, no start before
    // the latest end among the blockers can work, so jump straight there.
    // Every jump moves forward (a blocker always ends after the candidate),
    // so this terminates.
    long long candidate = range_start;
    while (candidate + duration <= range_end) {
        std::vector<int> hits = tree_.find_all_conflicts(candidate, candidate + duration);
        if (hits.empty()) {
            return candidate;
        }
        long long latest_end = candidate;
        for (int id : hits) {
            latest_end = std::max(latest_end, events_.at(id).get_end());
        }
        candidate = latest_end;
    }
    return std::nullopt;
}
