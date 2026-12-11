# 100. Same Tree

## 題目說明

給定兩棵二元樹的根節點 `p` 和 `q`，判斷這兩棵二元樹是否完全相同。

兩棵二元樹相同的條件：

- 具有完全相同的樹狀結構。
- 所有對應節點的數值皆相同。

## Approach 1 — Breadth-First Search (BFS)

### 解題思路

使用兩個 Queue 分別儲存兩棵二元樹的節點，並共用 `front` 和 `rear` 索引，使兩棵樹保持同步遍歷。

在將子節點放入 Queue 之前，先確認對應子節點的存在狀態及數值是否相同。

| 節點 A | 節點 B | 處理方式 |
|---|---|---|
| NULL | NULL | 略過 |
| NULL | 非 NULL | Return false |
| 非 NULL | NULL | Return false |
| 數值相同 | 數值相同 | Enqueue |
| 數值不同 | 數值不同 | Return false |

### Queue 狀態定義

- `front`：下一個待處理節點的位置。
- `rear`：下一個可寫入節點的位置。
- `rear - front`：目前待處理的節點數量。
- `front == rear`：所有已入列的節點皆已處理完成。

Queue 中的每一對節點都已確認位置對應且數值相同，但其子樹尚待驗證。

### 實作流程

1. 判斷兩個 Root Node 的存在狀態及數值。
2. 將兩個 Root Node 分別放入 Queue。
3. 比較當前節點的左子節點。
4. 比較當前節點的右子節點。
5. 若子節點存在且相同，將其放入對應的 Queue。
6. 更新 `front`，繼續處理下一組節點。
7. 當 Queue 清空時，回傳 `true`。

### 開發過程與修正

最初使用 `currentlevel` 和 `nextlevel` 記錄每一層的節點數量，後來發現本題不需要取得節點所在的層級。

Queue 本身已經能夠維持 BFS 的遍歷順序，因此移除層級計數器及內層迴圈，簡化狀態管理。

另外，不能以遇到 Leaf Node 作為終止條件，因為 Queue 中可能仍有其他尚未處理的節點。

實作過程中也曾遺漏數值不同時的 `else` 分支，導致不相同的節點被直接略過。透過完整列舉所有可能的節點狀態，修正了此問題。

### Complexity Analysis

- Time Complexity：O(n)
- Space Complexity：O(n)

其中 n 為節點數量的規模。本實作使用兩個固定容量的線性 Queue，依照題目限制，各配置 100 個節點指標。

## Approach 2 — Recursive Depth-First Search (DFS)

### 解題思路

BFS 和 DFS 的共同目的，是依照特定順序遍歷二元樹中的節點。

BFS 使用 Queue 管理尚未處理的節點，而 Recursive DFS 則透過 Call Stack 保存尚未完成的函式呼叫。

為了理解遞迴，先將問題拆解為兩個部分：

1. 如何透過遞迴遍歷二元樹。
2. 如何比較兩棵二元樹並傳遞比較結果。

### 建立基本的遞迴遍歷架構

```c
void traverse(struct TreeNode* root)
{
    if(root == NULL)
        return;

    printf("value: %d\r\n", root->val);

    traverse(root->left);
    traverse(root->right);
}
```

透過上述架構，可以在不使用 Queue、索引或迴圈的情況下，完成二元樹的前序遍歷（Preorder Traversal）。

當左子樹尚未處理完成時，當前函式的參數及返回位置會保留於 Call Stack 中。

左子樹處理完成後，程式返回原本的 Stack Frame，繼續執行右子樹的遍歷。

### Base Case

遞迴函式必須先處理 NULL Pointer，避免存取不存在的節點。

- 兩個節點皆為 NULL：回傳 `true`。
- 僅其中一個節點為 NULL：回傳 `false`。
- 兩個節點皆存在：繼續比較數值。

### 回傳值的傳遞

每一次 `isSameTree()` 呼叫所回傳的結果，代表該次呼叫負責的整棵子樹是否相同，而不只是當前節點的比較結果。

因此，當前節點的數值相同時，不能立即回傳 `true`，因為左右子樹可能尚未完成驗證。

只有以下三個條件全部成立，才能回傳 `true`：

- 當前節點數值相同。
- 左子樹相同。
- 右子樹相同。

若任意條件不成立，即可提前回傳 `false`，不需要繼續遍歷剩餘的節點。

### C Implementation

```c
bool isSameTree(struct TreeNode* p, struct TreeNode* q)
{
    if(p == NULL || q == NULL)
    {
        if(p == NULL && q == NULL)
            return true;
        else
            return false;
    }

    if(p->val != q->val)
        return false;

    bool left = isSameTree(p->left, q->left);

    if(left == false)
        return false;

    bool right = isSameTree(p->right, q->right);

    if(right == false)
        return false;

    return true;
}
```

### Complexity Analysis

- Time Complexity：O(n)
- Space Complexity：O(h)

其中 h 為二元樹的高度。

- Balanced Binary Tree：O(log n)
- Skewed Binary Tree：O(n)

額外空間主要來自遞迴過程中的 Call Stack。

## Performance Comparison

| Method | Test Cases | Runtime | Memory |
|---|---|---|---|
| BFS | 68/68 | 0 ms | 9.10 MB |
| Recursive DFS | 68/68 | 0 ms | 8.78 MB |

兩種解法皆通過所有測資。

上述記憶體使用量為 LeetCode 單次提交結果，實際測量數值可能有所波動。

## Learning Notes

### 1. 狀態定義的重要性

變數的定義會直接影響初始化、更新方式及終止條件。

例如，`rear` 可以代表最後一個已寫入的位置，也可以代表下一個可寫入的位置。兩種定義皆可使用，但必須維持一致的操作邏輯。

### 2. 移除不必要的狀態

BFS 不一定需要記錄目前的遍歷層級。

若某個狀態不參與任何決策，也不影響最終結果，就應重新評估是否需要保留該狀態。

### 3. 完整的條件分析

撰寫條件判斷時，應先列舉所有可能的輸入狀態，確認每一種情況皆具有對應的處理方式，避免因遺漏分支而產生錯誤。

### 4. 遞迴的本質

最初嘗試直接思考如何使用遞迴解題，卻難以同時掌握遍歷流程與回傳值的變化。

後來將問題拆解，先理解如何使用 Call Stack 遍歷每一個節點，再加入比較條件與回傳值，才逐步建立完整的遞迴架構。

遞迴不只是縮短程式碼，而是將部分狀態管理交由 Call Stack 負責。

**向下呼叫是分配工作，向上回傳是交付結果。**

理解每一次函式呼叫的責任，比試圖同時追蹤所有 Stack Frame 更重要。