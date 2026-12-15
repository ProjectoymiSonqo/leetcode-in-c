# 217. Contains Duplicate

## Difficulty
Easy

## Topics
Array, Hash Table, Sorting, Linked List

## Problem Description

Given an integer array `nums`, return `true` if any value
appears at least twice in the array, and return `false`
if every element is distinct.

## Approach

### Hash Table with Separate Chaining

Instead of sorting the input array, I implemented a hash
table from scratch using a dynamically allocated array
of linked list pointers.

Each bucket contains a linked list to handle hash
collisions.

### 1. Hash Table Initialization

The table capacity is determined by the input array size.

```c
int tablesize = numsSize * 2 + 1;

struct ListNode **table =
    calloc(tablesize, sizeof(struct ListNode *));
```

This keeps the maximum load factor below 0.5.

### 2. Hash Function

Use the modulo operation to map each integer to a
bucket index.

```c
index = nums[i] % tablesize;

if(index < 0)
    index += tablesize;
```

Negative hash values are adjusted to ensure that every
index is within the valid range.

### 3. Collision Handling

Separate chaining is used to handle hash collisions.

Each bucket points to an independent linked list.

For example, with a table size of 35:

```text
Bucket[10] -> 500 -> NULL
Bucket[18] -> 88 -> 53 -> 123 -> NULL
Bucket[23] -> -12 -> NULL
Bucket[33] -> 158 -> NULL
```

When a value maps to an occupied bucket, traverse its
linked list to check whether the value already exists.

- If the value exists, set `result` to `true`.
- Otherwise, allocate a new node and insert it at the
  head of the linked list.

### 4. Head Insertion

New nodes are inserted at the beginning of each linked
list instead of being appended to the tail.

```c
newnode->val = nums[i];
newnode->next = table[index];
table[index] = newnode;
```

This allows insertion in O(1) time after the duplicate
check has been completed.

### 5. Memory Management

All dynamically allocated nodes and the bucket array
must be released before returning the result.

A dedicated cleanup function is implemented to avoid
duplicated cleanup logic.

```c
void freespace(int tablesize, struct ListNode ***ptable)
{
    if(ptable == NULL || *ptable == NULL)
        return;

    struct ListNode **table = *ptable;

    for(int i = 0; i < tablesize; i++)
    {
        struct ListNode *current = table[i];

        while(current != NULL)
        {
            struct ListNode *nextnode = current->next;
            free(current);
            current = nextnode;
        }
    }

    free(table);
    *ptable = NULL;
}
```

### 6. Triple Pointer

The cleanup function receives the address of the
original hash table pointer.

```c
freespace(tablesize, &table);
```

Since `table` is a double pointer, a triple pointer
is required to modify the original pointer through
the function.

| Expression | Type |
|------------|------|
| `ptable` | `struct ListNode ***` |
| `*ptable` | `struct ListNode **` |
| `(*ptable)[i]` | `struct ListNode *` |
| `(*ptable)[i]->val` | `int` |

Setting `*ptable = NULL` updates the caller's pointer
after the allocated memory has been released.

This exercise helped me understand that pointer levels
are determined by which object a function needs to
access or modify.

### 7. Error Handling

Both `calloc()` and `malloc()` are checked for
allocation failures.

If node allocation fails, all previously allocated
resources are released before returning.

The current boolean interface cannot distinguish
allocation failure from the absence of duplicates.
A production implementation should provide a separate
error reporting mechanism.

## Complexity Analysis

| Operation | Complexity |
|-----------|------------|
| Hash Table Initialization | O(n) |
| Hash Function | O(1) |
| Average Lookup | O(1) |
| Worst-case Lookup | O(n) |
| Head Insertion | O(1) |
| Memory Cleanup | O(n) |
| Average Total Time | O(n) |
| Worst-case Total Time | O(n²) |
| Space Complexity | O(n) |

The average time complexity assumes a sufficiently
uniform distribution of hash values.

## Submission Result

- Status: Accepted
- Test Cases: 80 / 80
- Runtime: 82 ms (Beats 5.06%)
- Memory: 39.12 MB (Beats 5.01%)

## Performance Analysis

Although the average time complexity is O(n), the
actual runtime is relatively high.

Possible reasons include:

- Frequent dynamic memory allocation.
- Individual memory deallocation for each node.
- Additional pointer storage in linked list nodes.
- Poor cache locality.
- Pointer chasing during linked list traversal.

These are potential bottlenecks rather than confirmed
profiling results.

## Potential Improvements

### Memory Pool

Preallocate a contiguous block of memory for all nodes.

```c
struct ListNode *pool =
    malloc(numsSize * sizeof(*pool));
```

This would preserve the separate chaining architecture
while reducing individual memory allocation and
deallocation operations.

### Open Addressing

Replace linked lists with an array-based collision
handling mechanism, such as linear probing.

This may improve cache locality and reduce memory
allocation overhead.

Neither optimization is implemented in this version.

## Key Takeaways

- Implementing a hash table from scratch.
- Understanding hash functions and load factors.
- Handling hash collisions using separate chaining.
- Combining hash tables with linked lists.
- Managing dynamically allocated memory.
- Handling memory allocation failures.
- Understanding double and triple pointers.
- Understanding pass-by-value semantics in C.
- Refactoring duplicated resource cleanup logic.
- Understanding the difference between theoretical
  time complexity and actual execution performance.

## Personal Reflection

Although this problem is classified as Easy, implementing
a hash table from scratch provided an opportunity to
combine several fundamental C programming concepts.

I chose separate chaining because linked lists provide
an intuitive mechanism for handling hash collisions.

The objective of this implementation was not to achieve
the fastest runtime, but to understand the underlying
data structure, pointer semantics, and memory management.

The difficulty of a problem does not necessarily
determine the depth of knowledge that can be gained
from solving it.