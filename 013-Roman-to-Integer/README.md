# 13. Roman to Integer

## Difficulty
Easy

## Topics
Hash Table, Math, String

## Problem Description
Given a Roman numeral string `s`, convert it into an integer.

Roman numerals normally follow an additive rule, except for
six special subtractive combinations:

| Combination | Value |
|-------------|-------|
| IV          | 4     |
| IX          | 9     |
| XL          | 40    |
| XC          | 90    |
| CD          | 400   |
| CM          | 900   |

## Approach

### Sequential Traversal with Conditional Checking

Instead of using a hash table, I directly handle each Roman
numeral using conditional statements.

1. Initialize `sum` to zero.
2. Traverse the string from left to right.
3. When encountering `I`, `X`, or `C`, check the next
   character for a possible subtractive combination.
4. If a special combination is found, add its corresponding
   value and increment the index to skip the next character.
5. Otherwise, add the value of the current character.
6. Return the accumulated sum.

## Example

Input: "MCMXCIV"

| Current | Next | Added Value | Sum  |
|---------|------|-------------|------|
| M       | C    | 1000        | 1000 |
| C       | M    | 900         | 1900 |
| X       | C    | 90          | 1990 |
| I       | V    | 4           | 1994 |

Output: 1994

## Complexity Analysis

- Time Complexity: O(n)
  - Traverse the input string only once.
  - Each character is processed at most once.

- Space Complexity: O(1)
  - Only a fixed number of variables are required.
  - No additional data structures are used.

## Submission Result

- Status: Accepted
- Test Cases: 3999 / 3999
- Runtime: 0 ms (Beats 100.00%)
- Memory: 10.94 MB (Beats 55.78%)

## Key Takeaways

- Handle special cases by checking adjacent characters.
- Skip already processed characters by incrementing the index.
- Use single quotes for character comparisons in C.
- Avoid repeated calls to `strlen()` during traversal.
- A hash table is not always necessary, even when the
  problem is categorized under Hash Table.

## Potential Improvements

- Replace repeated conditional statements with a lookup table.
- Generalize subtractive combinations by comparing the values
  of adjacent Roman numerals.
- Reduce code duplication while maintaining O(n) time
  and O(1) space complexity.