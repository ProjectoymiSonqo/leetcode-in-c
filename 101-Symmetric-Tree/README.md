# 101. Symmetric Tree

- Difficulty: Easy
- Language: C
- Approach: Recursive DFS — Mirror Traversal

## 1. Problem Description

給定一棵二元樹的根節點 `root`，判斷這棵二元樹是否以根節點為中心呈現鏡像對稱。

除了節點數值必須相同之外，左右子樹的結構也必須互為鏡像。

### Symmetric Tree

```text
        1
      /   \
     2     2
    / \   / \
   3   4 4   3
```

### Asymmetric Tree

```text
        1
      /   \
     2     2
      \     \
       3     3
```

## 2. Initial Thinking

最初認為這道題目比較適合使用 BFS，因為對稱性涉及同一層節點之間的相對位置，而 DFS 會優先向深處遍歷。

但經過討論後，發現 DFS 並沒有規定每次只能走訪一個節點，也沒有規定多棵樹必須使用相同的遍歷方向。

因此，可以先將根節點的左右子樹視為兩棵獨立的樹，再同時進行方向相反的 DFS。

這個想法結合了前面兩道題目的觀念：

- 100. Same Tree：同時遍歷兩棵二元樹。
- 226. Invert Binary Tree：理解左右子樹的鏡像關係。

## 3. Mirror Traversal Strategy

將根節點的左右子樹分別定義為 Tree A 與 Tree B。

```text
             root
            /    \
        Tree A   Tree B
           p        q
          / \      / \
         L   R    L   R
         |   |    |   |
         |   +----+   |
         +------------+
```

建立以下遍歷規則：

| Traversal | Tree A | Tree B |
|---|---|---|
| First | Right | Left |
| Second | Left | Right |

對應的遞迴架構：

```c
mirrorCheck(p->right, q->left);
mirrorCheck(p->left, q->right);
```

透過這個規則，可以在不記錄節點深度與相對位置的情況下，持續比較互為鏡像的節點。

## 4. Function Design

LeetCode 提供的函式介面只接收一個根節點：

```c
bool isSymmetric(struct TreeNode* root);
```

但鏡像遍歷需要同時操作兩個節點指標，因此自行建立 Helper Function。

```c
bool mirrorCheck(struct TreeNode* p,
                 struct TreeNode* q);
```

將兩個函式的責任分離：

- `isSymmetric()`：初始化、入口條件檢查與左右子樹拆分。
- `mirrorCheck()`：遞迴遍歷、結構比較與結果回傳。

演算法不需要受限於題目提供的函式介面，可以根據實際需求設計內部函式。

## 5. Comparison Logic

沿用第 100 題 Same Tree 的比較邏輯。

| Condition | Result |
|---|---|
| Both nodes are NULL | true |
| Only one node is NULL | false |
| Node values are different | false |
| Either mirrored subtree is asymmetric | false |
| Both mirrored subtrees are symmetric | true |

當前節點數值相同並不代表整棵子樹對稱。

必須等待兩組鏡像子樹都完成比較後，才能回傳 `true`。

如果任一組比較失敗，則可以立即回傳 `false`，不需要繼續遍歷剩餘節點。

## 6. Final Solution

```c
bool mirrorCheck(struct TreeNode* p, struct TreeNode* q)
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

    bool leftresult = mirrorCheck(p->right, q->left);

    if(leftresult == false)
        return false;

    bool rightresult = mirrorCheck(p->left, q->right);

    if(rightresult == false)
        return false;

    return true;
}

bool isSymmetric(struct TreeNode* root)
{
    if(root == NULL)
        return true;

    if(root->left == NULL || root->right == NULL)
    {
        if(root->left == NULL && root->right == NULL)
            return true;
        else
            return false;
    }

    struct TreeNode *rootleft = root->left;
    struct TreeNode *rootright = root->right;

    return mirrorCheck(rootleft, rootright);
}
```

## 7. Comparison with Same Tree

第 100 題與第 101 題使用幾乎相同的遞迴比較架構，主要差異在於遍歷方向。

### 100. Same Tree

```c
isSameTree(p->left, q->left);
isSameTree(p->right, q->right);
```

### 101. Symmetric Tree

```c
mirrorCheck(p->right, q->left);
mirrorCheck(p->left, q->right);
```

兩道題目共用相同的 Base Case、數值比較及回傳邏輯。

只需要調整遍歷規則，就可以從相同結構比較轉換成鏡像結構比較。

## 8. Possible Refactoring

原始設計在入口函式中先檢查第一層的左右子樹，再進行拆分。

但由於 `mirrorCheck()` 本身已經具備完整的 NULL 判斷能力，因此入口函式也可以簡化為：

```c
bool isSymmetric(struct TreeNode* root)
{
    if(root == NULL)
        return true;

    return mirrorCheck(root->left, root->right);
}
```

這項調整並不是修正原始演算法的錯誤，而是將重複的判斷邏輯集中至 Helper Function。

## 9. Complexity Analysis

| Complexity | Result |
|---|---|
| Time Complexity | O(n) |
| Space Complexity | O(h) |
| Balanced Tree Space | O(log n) |
| Worst-case Space | O(n) |

- `n` 為二元樹的節點數量。
- `h` 為二元樹的高度。
- 最壞情況下需要比較整棵二元樹。
- 發現不對稱時可以提前終止。
- 額外空間主要來自遞迴的 Call Stack。
- 不需要額外配置 TreeNode，也不會修改原始二元樹。

## 10. Submission Result

| Item | Result |
|---|---|
| Status | Accepted |
| Test Cases | 201 / 201 |
| Runtime | 0 ms |
| Runtime Beats | 100.00% |
| Memory | 10.65 MB |
| Memory Beats | 77.24% |

## 11. Learning Notes

這次最大的收穫是打破了自己對 DFS 遍歷方式的既有認知。

DFS 並不限制每次只能處理一個節點，也不限制遍歷方向。只要能建立符合問題需求的遍歷規則，就可以利用遞迴同時處理多棵子樹。

另外，透過今天的三道 Binary Tree 題目，逐漸建立了一套通用的解題模型：

1. 定義遍歷規則。
2. 建立遞迴架構。
3. 定義終止條件。
4. 加入節點操作與比較條件。
5. 處理回傳值。

不需要每次遇到新的二元樹題目，都重新理解整個遞迴機制，而是可以將遞迴視為一個已經理解的工具，再根據問題需求調整它。

**先建立規則，再於規則之上建立解決問題的邏輯。**

從理解遞迴，到使用遞迴，再到根據需求改變遞迴的遍歷方式，是今天最重要的學習成果。

Completed on: 2026-12-11