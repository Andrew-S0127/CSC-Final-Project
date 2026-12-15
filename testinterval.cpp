#include "interval.h"
#include "brute_force.h"

#include <cmath>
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

static std::vector<int> ids_of(const std::vector<Event>& evs) {
    std::vector<int> out;
    for (const Event& e : evs) out.push_back(e.get_id());
    std::sort(out.begin(), out.end());
    return out;
}

int main() {

    // ---------- Part 1: structure tests (rotations, flips, height) ----------

    // Test 1: Left rotation
    interval a;

    a.insert(10, 15, 1);
    a.insert(20, 25, 2);

    std::cout << "Test 1: Left rotation" << std::endl;
    a.inorder();
    std::cout << "Height: " << a.height() << "\n\n";
    CHECK(a.check_invariants(), "test 1 invariants");


    // Test 2: Right rotation
    interval b;

    b.insert(30, 35, 1);
    b.insert(20, 25, 2);
    b.insert(10, 15, 3);

    std::cout << "Test 2: Right rotation" << std::endl;
    b.inorder();
    std::cout << "Height: " << b.height() << "\n\n";
    CHECK(b.check_invariants(), "test 2 invariants");


    // Test 3: Color flipping
    interval c;

    c.insert(20, 25, 1);
    c.insert(10, 15, 2);
    c.insert(30, 35, 3);

    std::cout << "Test 3: Color flipping" << std::endl;
    c.inorder();
    std::cout << "Height: " << c.height() << "\n\n";
    CHECK(c.check_invariants(), "test 3 invariants");


    // Test 4: Ascending insertion
    interval d;

    for (int i = 10, id = 1; i <= 70; i += 10, ++id) {
        d.insert(i, i + 5, id);
    }

    std::cout << "Test 4: Ascending insertion" << std::endl;
    d.inorder();
    std::cout << "Height: " << d.height() << "\n\n";
    CHECK(d.check_invariants(), "test 4 invariants");


    // Test 5: Descending insertion
    interval e;

    for (int i = 70, id = 1; i >= 10; i -= 10, ++id) {
        e.insert(i, i + 5, id);
    }

    std::cout << "Test 5: Descending insertion" << std::endl;
    e.inorder();
    std::cout << "Height: " << e.height() << "\n\n";
    CHECK(e.check_invariants(), "test 5 invariants");


    // ---------- Part 2: hand-written conflict edge cases ----------

    {
        interval t;
        t.insert(100, 200, 1);

        CHECK(t.collision(150, 160),  "nested query conflicts");
        CHECK(t.collision(50, 300),   "enclosing query conflicts");
        CHECK(t.collision(50, 101),   "overlap at left edge");
        CHECK(t.collision(199, 250),  "overlap at right edge");
        CHECK(!t.collision(200, 300), "touching end does NOT conflict");
        CHECK(!t.collision(50, 100),  "touching start does NOT conflict");
        CHECK(!t.collision(300, 400), "disjoint does not conflict");

        // two different events in the exact same slot must both be kept
        t.insert(100, 200, 2);
        std::vector<int> hits = t.find_all_conflicts(120, 130);
        std::sort(hits.begin(), hits.end());
        CHECK(hits.size() == 2 && hits[0] == 1 && hits[1] == 2,
              "identical intervals with different ids are both stored");

        // removing one leaves the other
        t.remove(100, 200, 1);
        hits = t.find_all_conflicts(120, 130);
        CHECK(hits.size() == 1 && hits[0] == 2, "remove by (start,end,id)");
        CHECK(t.check_invariants(), "edge-case tree invariants");

        // empty tree
        interval empty_tree;
        CHECK(!empty_tree.collision(0, 10), "empty tree has no conflicts");
        CHECK(empty_tree.find_all_conflicts(0, 10).empty(), "empty tree list is empty");

        // invalid interval is rejected
        bool threw = false;
        try { t.insert(5, 5, 9); } catch (const std::invalid_argument&) { threw = true; }
        CHECK(threw, "zero-length interval rejected");
    }
    std::cout << "Edge-case tests done\n\n";


    // ---------- Part 3: randomized differential test vs brute force ----------
    // Large base value so truncation to 32-bit would be caught.
    // Run twice: RANGE 5000 = very dense/overlapping calendar,
    // RANGE 1000000 = sparse calendar where many queries find no conflict.
    for (long long RANGE : {5000LL, 1000000LL}) {
        const long long BASE = 1700000000000LL; // epoch-milliseconds scale
        std::mt19937_64 rng(12345);

        auto rnd = [&](long long lo, long long hi) {
            return std::uniform_int_distribution<long long>(lo, hi)(rng);
        };

        interval tree;
        BruteForceCalendar brute;
        std::vector<Event> live;
        int next_id = 1;

        const int STEPS = 30000;
        long long queries = 0, nonempty_queries = 0;

        for (int step = 0; step < STEPS; ++step) {
            int op = (int)rnd(0, 99);

            if (op < 45) {
                // insert (sometimes duplicate an existing slot, sometimes touch one)
                long long s, e;
                if (!live.empty() && rnd(0, 9) == 0) {
                    const Event& src = live[(size_t)rnd(0, (long long)live.size() - 1)];
                    s = src.get_start();
                    e = src.get_end();
                } else if (!live.empty() && rnd(0, 9) == 1) {
                    const Event& src = live[(size_t)rnd(0, (long long)live.size() - 1)];
                    s = src.get_end(); // starts exactly where another ends
                    e = s + rnd(1, 200);
                } else {
                    s = BASE + rnd(0, RANGE);
                    e = s + rnd(1, 300);
                }
                Event ev(s, e, next_id++);
                tree.insert(ev.get_start(), ev.get_end(), ev.get_id());
                brute.add(ev);
                live.push_back(ev);
            }
            else if (op < 70) {
                // remove a random live event
                if (!live.empty()) {
                    size_t i = (size_t)rnd(0, (long long)live.size() - 1);
                    Event ev = live[i];
                    tree.remove(ev.get_start(), ev.get_end(), ev.get_id());
                    brute.remove(ev.get_id());
                    live[i] = live.back();
                    live.pop_back();
                }
            }
            else {
                // query (sometimes aligned to existing endpoints to hit touching cases)
                long long s, e;
                if (!live.empty() && rnd(0, 3) == 0) {
                    const Event& src = live[(size_t)rnd(0, (long long)live.size() - 1)];
                    if (rnd(0, 1)) { s = src.get_end();   e = s + rnd(1, 100); }
                    else           { e = src.get_start(); s = e - rnd(1, 100); }
                } else {
                    s = BASE + rnd(0, RANGE);
                    e = s + rnd(1, 400);
                }

                std::vector<int> expected = ids_of(brute.find_conflicts(s, e));
                std::vector<int> got = tree.find_all_conflicts(s, e);
                std::sort(got.begin(), got.end());

                ++queries;
                if (!expected.empty()) ++nonempty_queries;

                if (got != expected) {
                    CHECK(false, "find_all_conflicts disagrees with brute force at step "
                                     << step);
                }
                if (tree.collision(s, e) != !expected.empty()) {
                    CHECK(false, "collision() disagrees with brute force at step " << step);
                }
            }

            if (step % 250 == 0) {
                if (!tree.check_invariants()) {
                    CHECK(false, "invariants broken at step " << step);
                }
            }
            if (failures > 10) break; // don't flood the output
        }
        CHECK(tree.check_invariants(), "final invariants after random ops");

        std::cout << "Differential test (range " << RANGE << "): " << STEPS << " ops, " << queries
                  << " queries (" << nonempty_queries << " with conflicts), "
                  << live.size() << " events live at end, height " << tree.height()
                  << "\n\n";
    }


    // ---------- Part 4: sorted input stays balanced ----------
    {
        interval big;
        const int N = 100000;
        for (int i = 0; i < N; ++i) {
            big.insert(1700000000LL + 60LL * i, 1700000000LL + 60LL * i + 45, i);
        }
        int h = big.height();
        double bound = 2.0 * std::log2((double)N);
        std::cout << "Sorted insert of " << N << " events: height " << h
                  << " (bound 2*log2(n) = " << bound << ")\n\n";
        CHECK(h <= bound, "height stays within 2*log2(n) on sorted input");
        CHECK(big.check_invariants(), "invariants after 100K sorted inserts");

        // spot checks on the big tree
        CHECK(big.collision(1700000000LL + 60LL * 500 + 10, 1700000000LL + 60LL * 500 + 20),
              "conflict inside a stored event");
        CHECK(!big.collision(1700000000LL + 60LL * 500 + 45, 1700000000LL + 60LL * 501),
              "gap between events is free");
    }

    if (failures == 0) {
        std::cout << "ALL TESTS PASSED" << std::endl;
        return 0;
    }
    std::cout << failures << " FAILURE(S)" << std::endl;
    return 1;
}
