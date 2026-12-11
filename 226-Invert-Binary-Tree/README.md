# 226. Invert Binary Tree

- Difficulty: Easy
- Language: C
- Approach: Recursive DFS — Postorder Traversal
- Modification: In-place

## 1. Problem Description

給定一棵二元樹的根節點 `root`，將整棵二元樹左右反轉，並回傳反轉後的根節點。

反轉的對象是每個節點的左右子樹連接關係，而不是節點本身的數值。

### Example

```text
        1                      1
      /   \                  /   \
     2     3                3     2
    / \   / \      -->     / \   / \
   4   5 6   7            7   6 5   4
  /                                  \
 8                                    8
```

## 2. Initial Thinking

最初考慮使用 BFS 走訪整棵二元樹，並建立新的二元樹來保存反轉後的結構。

但進一步觀察後，發現不需要配置新的記憶體，也不需要移動節點本身，只需要交換每個節點的 `left` 與 `right` 指標。

因此改用遞迴 DFS，直接修改原本的二元樹。

## 3. Traversal Strategy

透過紙上推導，決定使用後序遍歷（Postorder Traversal）。

每個節點的處理順序如下：

1. 遍歷左子樹。
2. 遍歷右子樹。
3. 交換當前節點的左右指標。
4. 回傳當前節點。

以上方範例而言，節點的實際交換順序為：

```text
8 → 4 → 5 → 2 → 6 → 7 → 3 → 1
```

在離開當前 Stack Frame 前完成指標交換，此時左右子樹都已經完成反轉。

## 4. Establishing the Recursive Framework

先將遍歷機制與題目的操作邏輯分離。

```c
struct TreeNode* invertTree(struct TreeNode* root)
{
    if(root == NULL)
        return NULL;

    invertTree(root->left);
    invertTree(root->right);

    // Node operation

    return root;
}
```

建立完整的遍歷架構後，只需要思考當前節點應該執行什麼操作。

遞迴的 Call Stack 會保留各層函式的區域變數與執行狀態，因此不需要額外建立 Queue 或手動管理 Stack。

## 5. Node Operation

使用暫存指標保存原本的左子樹位址，再交換左右指標。

```c
struct TreeNode *temp = root->left;

root->left = root->right;
root->right = temp;
```

這個操作不會改變當前節點本身的記憶體位址，也不需要重新配置任何 TreeNode。

## 6. Final Solution

```c
struct TreeNode* invertTree(struct TreeNode* root)
{
    if(root == NULL)
        return NULL;

    invertTree(root->left);
    invertTree(root->right);

    struct TreeNode *temp = root->left;
    root->left = root->right;
    root->right = temp;

    return root;
}
```

## 7. Return Value and Side Effect

最初的實作使用兩個區域變數接收遞迴的回傳值：

```c
struct TreeNode *left = invertTree(root->left);
struct TreeNode *right = invertTree(root->right);
```

但由於本題採用原地修改（In-place Modification），子樹的反轉結果已經直接反映在原本的記憶體中，且子樹根節點的位址不會改變。

因此不需要接收遞迴的回傳值，可以直接呼叫函式並移除冗餘變數。

這也讓我進一步理解 Return Value 與 Side Effect 的差異。

## 8. Complexity Analysis

| Complexity | Result |
|---|---|
| Time Complexity | O(n) |
| Space Complexity | O(h) |
| Best-case Space | O(log n) |
| Worst-case Space | O(n) |

- `n` 為二元樹的節點數量。
- `h` 為二元樹的高度。
- 每個非空節點只需要執行一次指標交換。
- 額外空間主要來自遞迴的 Call Stack。
- 不需要配置新的 TreeNode。

## 9. Submission Result

| Item | Result |
|---|---|
| Status | Accepted |
| Test Cases | 77 / 77 |
| Runtime | 0 ms |
| Runtime Beats | 100.00% |
| Memory | 8.99 MB |
| Memory Beats | 90.38% |

## 10. Learning Notes

這次解題最大的收穫並不是學會如何反轉二元樹，而是進一步理解遞迴作為一種工具的價值。

在處理 Binary Tree 時，可以將問題拆解成三個部分：

- Traversal：如何遍歷整棵樹。
- Node Operation：當前節點需要執行什麼操作。
- Return Value：需要向上一層傳遞什麼資訊。

當遍歷規則建立完成後，就可以根據不同題目的需求，在適當的執行位置加入條件或操作。

此外，遞迴能夠利用 Call Stack 自動保存各層的節點指標與執行進度，減少手動管理狀態的邏輯。

遞迴並沒有消除記憶體的使用，而是將部分狀態管理交由函式呼叫機制處理。

**先建立遍歷規則，再於規則之上建立問題的解決邏輯。**

這是本次解題所建立的思考模型。