# Median of Two Sorted Arrays (C++)

Find the median of two sorted arrays in logarithmic time. This is LeetCode problem 4.

## Approach

Binary search on the shorter array for a cut that splits both arrays into equal halves, with everything on the left no larger than everything on the right. The median comes from the values beside the cut.

- Time: O(log(min(m, n)))
- Space: O(1)

## Run the tests

```sh
g++ -std=c++17 -Wall -Wextra -o test test.cpp && ./test
```
