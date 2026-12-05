# 55. Jump Game

## Problem Information

- Difficulty: Medium
- Topics: Array, Greedy
- Language: C
- Status: Accepted
- Test Cases: 178/178
- Runtime: 0 ms (Beats 100%)
- Memory: 10.91 MB (Beats 94.06%)

## 1. Initial Thought

Each element represents the maximum jumping distance from its current position.

Instead of choosing the largest value in the reachable range, we should consider both the index and the jumping distance.

Define the weight of each position as:

`weight[i] = i + nums[i]`

The weight represents the farthest index that can be reached from position `i`.

## 2. Greedy Strategy

For each iteration:

1. Determine all reachable positions from the current checkpoint.
2. Calculate the weight of each candidate.
3. Select the candidate with the maximum weight.
4. Move the checkpoint to the selected position.
5. Repeat until the last index is reachable or no further movement is possible.

## 3. Reasoning and Verification

### Case 1: Equal Weights

Input: `[3, 5, 4, 3, 0, 0, 1, 0]`

| Index | Value | Weight | Reachable Range |
|---|---|---|---|
| 1 | 5 | 6 | 2–6 |
| 2 | 4 | 6 | 3–6 |
| 3 | 3 | 6 | 4–6 |

All three candidates have the same maximum reachable index.

Selecting an earlier candidate allows us to reach the later candidates. Selecting a later candidate skips some earlier positions, but those skipped candidates cannot extend the reachable boundary beyond the maximum weight.

Therefore, candidates with the same maximum weight are equivalent in terms of reaching the destination.

### Case 2: Maximum Weight at a Later Index

Input: `[3, 3, 3, 3, 0, 0, 1, 0]`

| Index | Weight |
|---|---|
| 1 | 4 |
| 2 | 5 |
| 3 | 6 |

Select index 3.

Although earlier candidates are skipped, none of them can extend the reachable boundary beyond index 6.

### Case 3: Maximum Weight at an Earlier Index

Input: `[3, 5, 3, 2, 0, 0, 1, 0]`

| Index | Weight |
|---|---|
| 1 | 6 |
| 2 | 5 |
| 3 | 5 |

Select index 1.

Its reachable range covers the reachable ranges of the other candidates.

The resulting jumping path is:

`0 → 1 → 6 → 7`

The maximum reachable boundary expands as:

`3 → 6 → 7`

Since the final index is reachable, return `true`.

## 4. Implementation

```c
bool canJump(int* nums, int numsSize)
{
    int checkpoint = 0;
    int range = nums[checkpoint];
    int large_weight = nums[0];
    int large = 0;
    int size = numsSize - 1;

    while (1)
    {
        if (large_weight >= size)
            return true;

        checkpoint = large;
        range = nums[checkpoint];

        if (nums[checkpoint] == 0)
            break;

        for (int i = checkpoint + 1;
             i <= checkpoint + range && i < numsSize;
             i++)
        {
            if (i + nums[i] >= large_weight)
            {
                large_weight = i + nums[i];
                large = i;
            }
        }
    }

    return false;
}
```

## 5. Debugging Notes

### Relative Distance vs. Absolute Position

The initial implementation incorrectly used:

```c
i < range + 1
```

Since `range` represents a relative jumping distance, the correct upper boundary is:

```c
i <= checkpoint + range
```

### Redundant Distance Accumulation

The initial implementation introduced a variable `cnt` to accumulate jumping distances.

However, the maximum jumping distance is not necessarily the actual distance traveled. Accumulating these values may produce incorrect results.

Since `large_weight` already represents the farthest reachable absolute index, `cnt` is unnecessary.

### Uninitialized Variable

Reading `large_weight` before initialization causes undefined behavior.

The correct initial value is:

```c
int large_weight = nums[0];
```

### Persistent State

Instead of resetting `large_weight` during every iteration, preserve it across iterations.

This ensures that the maximum reachable boundary never decreases.

When multiple candidates have the same weight, using `>=` selects the rightmost candidate.

## 6. Complexity Analysis

- Space Complexity: O(1)
- Time Complexity: O(n)

Although the implementation contains nested loops and overlapping search ranges, selecting the rightmost maximum-weight candidate prevents previously scanned positions from becoming the next checkpoint.

Each position is examined at most twice, resulting in linear time complexity.

## 7. Further Optimization

The current implementation may repeatedly examine overlapping ranges.

For example:

- First iteration: index 1–3
- Second iteration: index 2–6
- Repeated positions: index 2–3

Since the array is immutable during execution, recalculating these weights is unnecessary.

A possible improvement is to maintain the farthest reachable boundary without explicitly selecting the next jumping position.

This optimization is left for future exploration.

## 8. Key Takeaways

- Consider both relative distance and absolute position.
- Define the physical meaning of each state variable before implementation.
- Avoid introducing redundant variables that represent existing information.
- Greedy decisions should be supported by reasoning rather than intuition alone.
- Nested loops do not necessarily imply quadratic time complexity.
- Understanding why an algorithm works is more important than memorizing its implementation.