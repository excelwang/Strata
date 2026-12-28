#include "../engine/src/program/promotion_boundary.hpp"
#include <cassert>

int main() {
    using namespace strata::program;
    assert(promotion_boundary(nullptr) == 0);
    const char* invalid[] = {"", "1", "0", "22", "3 ", "4", "-2"};
    for (auto v : invalid) assert(promotion_boundary(v) == 0);
    for (int boundary = 2; boundary <= 3; ++boundary) {
        assert(promotion_boundary(boundary == 2 ? "2" : "3") == boundary);
        int age = 1;
        assert(!publish_this_window(boundary, false, age) && age == 0);
        for (int group = 0; group < 5; ++group) {
            for (int w = 1; w < boundary; ++w)
                assert(!publish_this_window(boundary, true, age) && age == w);
            assert(publish_this_window(boundary, true, age));
            age = 0; // successful commit in apply_pending
        }
    }
}
