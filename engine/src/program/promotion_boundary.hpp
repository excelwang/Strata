#pragma once

namespace strata::program {
// Serial zero-stall path only. Count verification windows, not output tokens.
// The pending map is owned by the request thread at this boundary.
inline int promotion_boundary(const char* value) {
    return value && (value[0] == '2' || value[0] == '3') && !value[1] ? value[0] - '0' : 0;
}

inline bool publish_this_window(int boundary, bool has_pending, int& age) {
    if (!has_pending) {
        age = 0;
        return false;
    }
    // apply_pending resets age after the table is committed.
    return ++age >= boundary;
}
} // namespace strata::program
