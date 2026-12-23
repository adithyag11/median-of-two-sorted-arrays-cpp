#include <iostream>

#include "solution.hpp"

static int failures = 0;

#define CHECK(expr)                                                       \
    do {                                                                  \
        if (!(expr)) {                                                    \
            std::cerr << "FAILED line " << __LINE__ << ": " #expr "\n";   \
            ++failures;                                                   \
        }                                                                 \
    } while (0)

int main() {
    Solution s;
    CHECK(s.findMedianSortedArrays({1, 3}, {2}) == 2.0);
    CHECK(s.findMedianSortedArrays({1, 2}, {3, 4}) == 2.5);
    CHECK(s.findMedianSortedArrays({}, {1}) == 1.0);
    // Compare against a plain sort for many small inputs.
    for (int m = 0; m <= 6; ++m) {
        for (int n = 0; n <= 6; ++n) {
            if (m + n == 0) continue;
            for (int seed = 0; seed < 50; ++seed) {
                std::vector<int> a, b;
                for (int i = 0; i < m; ++i) a.push_back((seed * 7 + i * 13) % 17 - 8);
                for (int i = 0; i < n; ++i) b.push_back((seed * 5 + i * 11) % 19 - 9);
                std::sort(a.begin(), a.end());
                std::sort(b.begin(), b.end());
                std::vector<int> all(a);
                all.insert(all.end(), b.begin(), b.end());
                std::sort(all.begin(), all.end());
                const int k = m + n;
                const double want = (all[(k - 1) / 2] + all[k / 2]) / 2.0;
                CHECK(s.findMedianSortedArrays(a, b) == want);
            }
        }
    }

    if (failures == 0) std::cout << "All tests passed\n";
    return failures != 0;
}
