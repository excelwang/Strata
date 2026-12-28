#pragma once
namespace strata::spec {
// Single-stream greedy DFlash2, four-row window. Never reduce the original
// width. Prices are measured median milliseconds per round on AIHOST.
inline int t4_df_extend(const float* p, int width, int mode) {
    if (!p || width < 1 || width >= 4 || mode != 1) return width;
    constexpr double cost[] = {0,25.5,30.0,35.3,41.8};
    double reach = 1, rows = 1, best = 0;
    int choice = width;
    for (int k = 1; k <= 4; ++k) {
        if (k > 1) {
            const float v = p[k-2];
            if (!(v >= 0 && v <= 1)) return width;
            reach *= v;
            rows += reach;
        }
        if (k < width) continue;
        const double score = rows / cost[k];
        if (score > best * 1.025) {
            choice = k;
            best = score;
        }
    }
    return choice;
}
}
