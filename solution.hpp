#pragma once

#include <algorithm>
#include <climits>
#include <stdexcept>
#include <vector>

class Solution {
public:
    double findMedianSortedArrays(const std::vector<int>& a, const std::vector<int>& b) {
        if (a.size() > b.size()) return findMedianSortedArrays(b, a);
        const int m = static_cast<int>(a.size()), n = static_cast<int>(b.size());
        if (m + n == 0) throw std::invalid_argument("both arrays are empty");

        const int half = (m + n + 1) / 2;
        int lo = 0, hi = m;
        while (true) {
            const int i = lo + (hi - lo) / 2;  // elements taken from a
            const int j = half - i;            // elements taken from b
            const int aLeft = i > 0 ? a[i - 1] : INT_MIN;
            const int aRight = i < m ? a[i] : INT_MAX;
            const int bLeft = j > 0 ? b[j - 1] : INT_MIN;
            const int bRight = j < n ? b[j] : INT_MAX;

            if (aLeft > bRight) {
                hi = i - 1;
            } else if (bLeft > aRight) {
                lo = i + 1;
            } else {
                const int left = std::max(aLeft, bLeft);
                if ((m + n) % 2) return left;
                return (static_cast<double>(left) + std::min(aRight, bRight)) / 2.0;
            }
        }
    }
};
