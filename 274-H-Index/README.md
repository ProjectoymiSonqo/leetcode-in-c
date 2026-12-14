# 274. H-Index

**Difficulty:** Medium  
**Language:** C  
**Approach:** Iterative Counting with Early Termination

## Problem Description

Given an array `citations`, where each element represents the number of citations received by a paper, return the researcher's H-Index.

The H-Index is the maximum integer `h` such that at least `h` papers have received at least `h` citations each.

## Approach

Instead of sorting the array, iteratively increase the target H-Index and verify whether the current target is achievable.

1. Initialize `target = 1`.
2. Reset `count` to zero before each iteration.
3. Traverse the array and count elements greater than or equal to `target`.
4. Terminate the traversal early when `count >= target`.
5. If `count < target`, return `target - 1`.
6. Otherwise, increment `target` and repeat.

Since the H-Index condition is monotonic, once a target becomes invalid, all greater targets must also be invalid.

## Example

Input: `[3, 0, 6, 1, 5]`

| Target | Count | Action |
|---|---|---|
| 1 | 1 | Continue |
| 2 | 2 | Continue |
| 3 | 3 | Continue |
| 4 | 2 | Return 3 |

Output: `3`

## Optimization

Early termination avoids unnecessary comparisons once enough valid elements have been found for the current target.

This approach does not require sorting, additional memory allocation, or modification of the input array.

## Complexity Analysis

- **Time Complexity:** O(n²) in the worst case.
- **Space Complexity:** O(1).

## Submission Result

- Status: Accepted
- Test Cases: 83 / 83
- Runtime: 0 ms (Beats 100.00%)
- Memory: 8.84 MB (Beats 55.29%)

## Key Takeaways

- Understand the mathematical definition before designing the algorithm.
- Use monotonic properties to determine termination conditions.
- Apply early termination to avoid unnecessary iterations.
- Separate validation logic from state transitions.
- Verify the expected result of a test case before assuming the implementation is incorrect.

## Future Improvements

- Sorting-based approach: O(n log n).
- Binary search on the answer: O(n log n).
- Counting-based approach: O(n) time with O(n) auxiliary space.