# 45. Jump Game II

## Problem Information

- **Difficulty:** Medium
- **Topics:** Array, Greedy, Dynamic Programming
- **Language:** C
- **Status:** Accepted (111/111 test cases)
- **Runtime:** 0 ms (Beats 100.00%)
- **Memory:** 9.29 MB (Beats 98.94%)

## 1. Problem Description

Given an integer array `nums`, where each element represents the maximum jumping distance from its current position, return the minimum number of jumps required to reach the last index.

Unlike Problem 55 (Jump Game), it is guaranteed that the last index is reachable.

## 2. Initial Thought

After solving Problem 55, I wanted to verify whether my previous greedy strategy could be extended to solve a minimum-jump problem.

The core idea remains the same: evaluate each reachable position using the following weight:

```c
weight = i + nums[i];
```

The weight represents the farthest index reachable by jumping from index `i`.

Instead of simply choosing the longest immediate jump, I select the position that provides the greatest potential reach for the following jump.

## 3. Greedy Strategy

The algorithm maintains four main variables:

| Variable | Description |
|---|---|
| `checkpoint` | Current position used to evaluate candidate landing positions |
| `weightpoint` | Selected position with the greatest potential reach |
| `weight` | Farthest reachable index within `move` jumps |
| `move` | Number of jumps associated with the current reachable boundary |

During each iteration:

1. Check whether the current reachable boundary covers the destination.
2. Evaluate all reachable candidate positions.
3. Select the candidate with the maximum weight.
4. Increment the jump counter.
5. Repeat until the destination is reachable.

When multiple candidates have the same weight, the rightmost candidate is selected.

## 4. Reasoning and Verification

Consider the following example:

```c
nums = [3, 5, 3, 2, 0, 0, 1, 0]
```

| Iteration | Weightpoint | Weight | Move |
|---|---:|---:|---:|
| Initialization | 0 | 3 | 1 |
| First search | 1 | 6 | 2 |
| Second search | 6 | 7 | 3 |

The selected jumping path is:

```text
Index:  0   1   2   3   4   5   6   7
Value:  3   5   3   2   0   0   1   0

        0 → 1 ─────────────────→ 6 → 7
```

The minimum number of jumps is 3.

The greedy strategy maximizes the reachable boundary for each jump. Positions behind the selected landing point cannot provide a greater reach than the selected candidate, since they have already been evaluated.

Therefore, selecting the maximum weight preserves the maximum reachable boundary for the next jump.

## 5. Implementation

```c
int jump(int* nums, int numsSize)
{
    int checkpoint = 0;
    int weightpoint = 0;
    int weight = nums[weightpoint];

    if (numsSize - 1 == 0)
        return 0;

    int move = 1;

    while (1)
    {
        if (weight >= numsSize - 1)
            return move;

        checkpoint = weightpoint;
        weight = 0;
        weightpoint = 0;

        for (int i = checkpoint + 1;
             i <= checkpoint + nums[checkpoint] && i < numsSize;
             i++)
        {
            if (i + nums[i] >= weight)
            {
                weight = i + nums[i];
                weightpoint = i;
            }
        }

        move++;
    }
}
```

## 6. Debugging Notes

### 6.1 Incorrect Jump Counting

In my initial implementation, both `move` and `weight` were initialized to zero.

```c
int move = 0;
int weight = 0;
```

However, the inner loop evaluates the potential reach of the next landing position.

Consider:

```c
nums = [2, 3, 1, 1, 4]
```

After the first iteration:

```c
weightpoint = 1;
weight = 4;
move = 1;
```

The termination condition is satisfied, but the algorithm incorrectly returns 1 instead of 2.

The problem is that `weight` represents the potential reach of an additional jump, while `move` represents the number of jumps already performed.

The two variables describe different stages of the jumping process.

### 6.2 Correcting the Initial State

For an array containing more than one element, at least one jump is required.

The initial reachable boundary should therefore be the maximum distance reachable from index 0 using one jump.

```c
int weight = nums[0];
int move = 1;
```

This establishes a consistent relationship between the reachable boundary and the jump counter.

### 6.3 Single-Element Edge Case

If the array contains only one element, the starting position is already the destination.

```c
if (numsSize - 1 == 0)
    return 0;
```

No jumping operation is required.

### 6.4 Loop Invariant

At the beginning of each iteration:

- `weight` represents the farthest index reachable within `move` jumps.
- `weightpoint` represents the selected position from which that boundary can be reached.
- If `weight` covers the destination, `move` is the minimum required number of jumps.

The original greedy search mechanism did not need to be redesigned. The issue was resolved by correcting the initialization and maintaining consistent state definitions.

## 7. Complexity Analysis

### Time Complexity: O(n)

Although the implementation contains nested loops, the search ranges advance toward the destination.

Because the rightmost candidate is selected when weights are equal, each array element is evaluated at most twice.

Some overlapping searches may occur, but the total number of evaluations remains linear.

### Space Complexity: O(1)

Only a fixed number of integer variables are required.

No additional arrays, dynamic memory allocation, or recursion are used.

## 8. Comparison with Problem 55

| Feature | Jump Game | Jump Game II |
|---|---|---|
| Problem | 55 | 45 |
| Objective | Determine reachability | Minimize jumps |
| Return type | `bool` | `int` |
| Greedy weight | `i + nums[i]` | `i + nums[i]` |
| Jump counter | Not required | Required |
| Reachability | Not guaranteed | Guaranteed |
| Time complexity | O(n) | O(n) |
| Space complexity | O(1) | O(1) |

Both problems can be solved using the same underlying greedy model.

The primary difference is the additional requirement to track the number of jumps consistently.

## 9. Further Optimization

The current implementation explicitly selects a landing position and may evaluate overlapping search ranges.

A potential optimization is to track reachable boundaries directly without explicitly selecting each landing position.

This approach is left for future exploration.

## 10. Key Takeaways

- A greedy model can be extended from a reachability problem to an optimization problem.
- Initialization establishes the initial state of an algorithm rather than simply assigning zero to variables.
- A counter must remain consistent with the state it represents.
- Potential actions and completed actions should be distinguished carefully.
- Defining loop invariants before implementation can help prevent off-by-one errors.
- A correct algorithmic model can still produce incorrect results when its state variables are inconsistent.

The main challenge in this problem was not developing a new greedy strategy, but translating an existing mathematical model into a consistent implementation.