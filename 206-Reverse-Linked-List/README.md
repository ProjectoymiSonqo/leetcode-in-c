# 206. Reverse Linked List

- Difficulty: Easy
- Language: C
- Topic: Linked List, Stack, Pointer
- Date: 2026/11/30
- Status: Accepted

## 1. 題目說明

給定一個 Singly Linked List 的 head，將整個 Linked List 反轉，並回傳反轉後的 head。

```text
Input:
1 -> 2 -> 3 -> 4 -> 5 -> NULL

Output:
5 -> 4 -> 3 -> 2 -> 1 -> NULL
```

Constraints:

- 節點數量：0 ~ 5000
- Node.val：-5000 ~ 5000

## 2. Method 1 — Stack-based Reversal

### 解題思路

利用 Stack 的 LIFO（Last In, First Out）特性完成 Linked List 的反轉。

第一次遍歷 Linked List，將每個 Node 的位址依序存入 Stack，再從 Stack 頂端依序取出 Node，重新建立節點之間的鏈結。

Stack 儲存的是 Node 的位址，而不是 Node 的數值，因此不需要額外建立新的 Node。

```text
Original Linked List:

1 -> 2 -> 3 -> 4 -> 5 -> NULL

Push into Stack:

        +---+
 TOP -> | 5 |
        | 4 |
        | 3 |
        | 2 |
        | 1 |
        +---+

Pop and reconnect:

5 -> 4 -> 3 -> 2 -> 1 -> NULL
```

### Implementation

```c
struct ListNode* reverseList(struct ListNode* head)
{
    struct ListNode *current=head;
    struct ListNode *stack[5000];
    int top=-1;

    if(head==NULL)
        return head;

    while(current!=NULL)
    {
        top++;
        stack[top]=current;
        current=current->next;
    }

    head=stack[top];
    current=head;

    while(top>0)
    {
        top--;
        current->next=stack[top];
        current=current->next;
    }

    current->next=NULL;

    return head;
}
```

### Debugging Notes

初次實作時，演算法的方向正確，但在 Pointer 操作與邊界條件上出現了幾個問題。

**1. Empty List**

當 head 為 NULL 時，Stack 不會存入任何節點，top 仍為 -1。

若直接執行：

```c
head=stack[top];
```

將造成陣列越界。

因此需要在遍歷前處理 Empty List。

**2. Pointer Movement**

重新建立鏈結時，除了修改 current->next，也必須移動 current。

```c
current->next=stack[top];
current=current->next;
```

若缺少第二行，將會持續覆蓋同一個 Node 的 next，而無法建立完整的 Linked List。

**3. Stack Boundary**

原先使用：

```c
while(top!=-1)
```

但由於迴圈內會先執行 top--，當 top 為 0 時，仍會進入迴圈並存取 stack[-1]。

因此修正為：

```c
while(top>0)
```

**4. Termination**

反轉完成後，原本的第一個 Node 會成為新的尾端。

必須將其 next 設為 NULL，避免保留原本的鏈結而形成 Cycle。

```c
current->next=NULL;
```

### Complexity Analysis

- Time Complexity: O(N)
- Space Complexity: O(N)，以一般化的 Stack 解法而言。

本實作使用固定容量為 5000 的 Pointer Array，因此實際配置空間為 O(C)，其中 C 為固定容量。

在 64-bit 系統中，該陣列需要：

```text
5000 × 8 Bytes = 40,000 Bytes
```

不需要使用 malloc() 或 free()。

### Submission Result

| Item | Result |
|---|---|
| Status | Accepted |
| Test Cases | 28 / 28 |
| Runtime | 0 ms |
| Runtime Beats | 100.00% |
| Memory | 11.84 MB |
| Memory Beats | 9.11% |

## 3. Method 2 — In-place Pointer Reversal

### 解題思路

第一種方法透過 Stack 保存所有 Node 的位址，但實際上可以在遍歷 Linked List 的同時，直接反轉每個 Node 的 next。

只需要三個 Pointer：

| Pointer | Description |
|---|---|
| prevstp | 已完成反轉的 Linked List 頭部 |
| currstp | 當前正在處理的 Node |
| nextstp | 下一個待處理的 Node |

整個反轉過程可以理解成兩條獨立的 Linked List。

```text
已反轉的部分          尚未反轉的部分

3 -> 2 -> 1 -> NULL   4 -> 5 -> NULL
^                     ^
prevstp               currstp
```

每次迴圈將一個 Node 從尚未處理的 Linked List 取出，並接到已反轉 Linked List 的頭部。

### Pointer Operation

初始化：

```c
struct ListNode *prevstp=NULL;
struct ListNode *currstp=head;
struct ListNode *nextstp=NULL;
```

每次迴圈執行四個步驟。

**Step 1 — 保存下一個節點**

```c
nextstp=currstp->next;
```

先保存下一個 Node 的位址，讓 currstp 在改變鏈結方向後，仍然可以繼續往原本的方向移動。

**Step 2 — 反轉當前鏈結**

```c
currstp->next=prevstp;
```

將當前 Node 的 next 指向前一個已完成反轉的 Node，改變鏈結方向。

**Step 3 — 更新 prevstp**

```c
prevstp=currstp;
```

反轉完成後，將 prevstp 移動至當前 Node，使其成為已反轉 Linked List 的新頭部。

**Step 4 — 更新 currstp**

```c
currstp=nextstp;
```

將 currstp 移動至先前保存的下一個 Node，準備下一次迴圈。

### Execution Flow

```text
Initial:

prevstp = NULL
currstp = 1

NULL     1 -> 2 -> 3 -> NULL

Iteration 1:

1 -> NULL     2 -> 3 -> NULL
^             ^
prevstp       currstp

Iteration 2:

2 -> 1 -> NULL     3 -> NULL
^                  ^
prevstp            currstp

Iteration 3:

3 -> 2 -> 1 -> NULL
^
prevstp

currstp = NULL
```

當 currstp 為 NULL 時，代表所有 Node 皆已完成反轉。

此時 prevstp 指向反轉後的 Linked List 頭部，因此回傳 prevstp。

### Implementation

```c
struct ListNode* reverseList(struct ListNode* head)
{
    struct ListNode *prevstp=NULL;
    struct ListNode *currstp=head;
    struct ListNode *nextstp=NULL;

    while(currstp!=NULL)
    {
        nextstp=currstp->next;
        currstp->next=prevstp;
        prevstp=currstp;
        currstp=nextstp;
    }

    return prevstp;
}
```

### Loop Invariant

每次迴圈開始與結束時：

- prevstp 指向已完成反轉的 Linked List。
- currstp 指向尚未處理的 Linked List。
- 所有原始 Node 都保留在這兩條 Linked List 中。
- 每次迴圈將一個 Node 從未處理的串列轉移至已反轉的串列。

透過這個模型，可以理解整個演算法，而不需要背誦 Pointer 操作的順序。

### Boundary Conditions

這個方法不需要額外撰寫 Empty List 或 Single Node 的判斷條件。

當 head 為 NULL 時，currstp 也為 NULL，迴圈不會執行，直接回傳 prevstp，也就是 NULL。

當只有一個 Node 時，由於 prevstp 初始為 NULL，第一次反轉就會自然將該 Node 的 next 設為 NULL。

正確的初始狀態讓邊界條件自然成立。

### Complexity Analysis

- Time Complexity: O(N)
- Space Complexity: O(1)

僅使用三個輔助 Pointer，不需要額外的陣列或動態記憶體配置。

### Submission Result

| Item | Result |
|---|---|
| Status | Accepted |
| Test Cases | 28 / 28 |
| Runtime | 0 ms |
| Runtime Beats | 100.00% |
| Memory | 11.28 MB |
| Memory Beats | 36.05% |

## 4. Comparison

| Item | Stack-based | In-place |
|---|---|---|
| Time Complexity | O(N) | O(N) |
| Space Complexity | O(N)* | O(1) |
| Traversal | Two passes | One pass |
| Auxiliary Pointer Capacity | 5000 | 3 |
| Dynamic Allocation | No | No |
| Runtime | 0 ms | 0 ms |
| Memory | 11.84 MB | 11.28 MB |
| Memory Beats | 9.11% | 36.05% |

\* Stack 方法的一般化空間複雜度為 O(N)，本實作使用固定容量的陣列。

### Auxiliary Pointer Storage

| Architecture | Stack-based | In-place |
|---|---:|---:|
| 32-bit | 20,000 Bytes | 12 Bytes |
| 64-bit | 40,000 Bytes | 24 Bytes |

以上僅比較 Stack 陣列與三個輔助 Pointer 的理論儲存空間，不包含其他區域變數、函式參數及編譯器最佳化的影響。

LeetCode 實測的整體記憶體用量下降約 4.73%，但測量結果包含執行環境的額外開銷，不能直接視為演算法本身的記憶體差異。

## 5. Embedded System Perspective

在 Embedded System 中，記憶體資源通常比一般電腦有限。

以 32-bit STM32 為例，5000 個 Pointer 的陣列就需要約 20 KB 的記憶體。如果配置於 Function Stack，可能造成 Stack Overflow，尤其是在 FreeRTOS Task 中。

In-place Reversal 的額外空間需求不會隨節點數量增加，因此更適合記憶體資源有限的系統。

這也說明了即使兩個演算法具有相同的 Time Complexity，Space Complexity 仍然可能是系統設計的重要考量。

## 6. Learning Notes

### Stack 與 Linked List 的關係

Stack-based Reversal 利用額外的 Stack 實現 LIFO。

In-place Reversal 則直接利用 Linked List 本身，每次將當前 Node 插入已反轉串列的頭部。

這個操作本質上類似 Linked List-based Stack 的 Push。

兩種方法具有相似的反轉思維，但第二種方法省去了中間的儲存媒介。

### 理解與熟練度的差異

一段時間沒有練習 Linked List 後，雖然仍然能快速建立演算法模型，但在實作時容易出現以下問題：

- 遺漏 Pointer 的移動。
- 忽略陣列索引的邊界條件。
- 未完整考慮 Empty List。
- 對 Pointer 操作的執行順序不夠熟悉。

這些問題反映出理解資料結構與熟練操作資料結構，是兩個不同的學習階段。

後續應定期重新實作已完成的題目，恢復 C 語言與 Pointer 操作的熟練度，而不只是持續增加解題數量。

### Learning Process

```text
Independent Algorithm Design
            |
       Implementation
            |
         Debugging
            |
      Accepted (Stack)
            |
  Learn In-place Reversal
            |
  Explain Pointer Operations
            |
  Independent Implementation
            |
    Accepted (In-place)
```

第一種解法為自主構思與實作，第二種解法經由 AI 說明後，透過口述執行流程確認理解，再自行重新實作並提交。

學習的目標不是記住四行 Pointer 操作，而是理解每個 Pointer 的角色、操作順序，以及整個 Linked List 在反轉過程中的狀態變化。