//First, we need to construct a class for a proposed event. The variables will utilize start, end, and id variables so the user can tell what 
//kind of event it is and its start and end unix epoch. The start and end will utilize their unix epoch value so we can take day, month, 
//and year into account as well instead of just time.
//I will also include a constructor that will throw an error if the end time falls before the start time, getter functions to return the
//private values, and helper functions that will compare the start and end unix epochs to make sure they don't conflict. 

#include <stdexcept>

class Event {
private:
    long long start;
    long long end;
    int id;

public:
    Event(int start, int end, int id) : start(start), end(end), id(id) {
        if (start >= end) {
            throw std::invalid_argument("Event must have start < end");
        }
    }

    int get_start() const { return start; }
    int get_end() const { return end; }
    int get_id() const { return id; }

    // Half-open intervals [start, end): touching endpoints don't conflict
    bool overlaps(const Event& other) const {
        return start < other.end && other.start < end;
    }
    
    // Overload for querying with a raw interval
    bool overlaps(int s, int e) const {
        return start < e && s < end;
    }
};