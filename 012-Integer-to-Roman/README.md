# 12. Integer to Roman

## Problem Information

- Difficulty: Medium
- Language: C
- Topics: Math, String, Lookup Table
- Status: Accepted

## Approach

This solution uses digit decomposition and a lookup table to convert an integer into a Roman numeral.

Instead of generating the Roman numeral directly, I first construct an intermediate representation that records the occurrence count of each Roman symbol.

The conversion is divided into five stages:

1. Decompose the integer into thousands, hundreds, tens, and ones.
2. Encode each digit into a 13-element occurrence table.
3. Calculate the required string length.
4. Allocate memory for the result.
5. Serialize the occurrence table into a Roman numeral string.

## Data Representation

Two arrays share the same index mapping:

```c
int table[13] = {0};

const char *symbol[13] = {
    "M", "CM", "D", "CD", "C",
    "XC", "L", "XL", "X",
    "IX", "V", "IV", "I"
};
```

- `table[i]` represents the occurrence count of a Roman symbol.
- `symbol[i]` represents the corresponding Roman symbol.

### Example: 3999

```text
Index:   0   1  2   3  4   5  6   7  8   9  10  11  12
Symbol:  M  CM  D  CD  C  XC  L  XL  X  IX   V  IV   I
Count:   3   1  0   0  0   1  0   0  0   1   0   0   0
```

Serialization result:

```text
MMM + CM + XC + IX
        ↓
MMMCMXCIX
```

## String Serialization

The output string is generated using `memcpy()` and a write-position variable.

```c
int Rompos = 0;

for (int i = 0; i < 13; i++)
{
    int symbolLen = strlen(symbol[i]);

    for (int j = 0; j < table[i]; j++)
    {
        memcpy(Roman + Rompos, symbol[i], symbolLen);
        Rompos += symbolLen;
    }
}

Roman[Rompos] = '\0';
```

This approach handles both single-character and double-character Roman symbols without additional conditional branches.

## Complexity Analysis

- Time Complexity: O(1)
- Auxiliary Space Complexity: O(1)
- Output Space Complexity: O(1)

The input is restricted to integers between 1 and 3999. The lookup table contains exactly 13 entries, and the maximum output length is 15 characters, excluding the null terminator.

## Submission Result

| Metric | Result |
|---|---|
| Status | Accepted |
| Test Cases | 3999 / 3999 |
| Runtime | 5 ms |
| Runtime Percentile | 37.05% |
| Memory | 9.72 MB |
| Memory Percentile | 56.38% |

## Learning Outcomes

- Digit decomposition
- Intermediate data representation
- Lookup table design
- Dynamic memory allocation
- String serialization
- Memory copying using `memcpy()`
- Write-position management
- Pattern recognition and abstraction

## Reflection

During implementation, I noticed that the encoding logic for hundreds, tens, and ones was almost identical. Only the input digit and the table offset were different.

Writing these repetitive operations manually helped me recognize when abstraction becomes necessary.

Rather than optimizing this particular solution, I decided to preserve the original implementation as a record of my learning process.

The most important lesson from this problem is not how to convert integers into Roman numerals efficiently, but how to recognize repetitive behavior and identify opportunities for abstraction.

> When I notice myself performing repetitive operations, I should start thinking about how to abstract them.

Understanding low-level operations does not mean that every low-level operation needs to be implemented manually.