# 102. Binary Tree Level Order Traversal

## 解題結果

- Difficulty：Medium
- Language：C
- Algorithm：BFS (Breadth-First Search)
- Status：Accepted (35/35)
- Runtime：18 ms — Beats 5.03%
- Memory：35.91 MB — Beats 5.21%

## 解題思路

本題延續第 104 題 Maximum Depth of Binary Tree 的 BFS 架構。

第 104 題只需要計算二元樹的深度，而本題需要將每一層的節點數值依序儲存並回傳。

由於每一層的節點數量不固定，因此需要建立 Jagged Array（不規則陣列），並透過動態記憶體配置管理各層的資料空間。

### 1. BFS Queue

使用固定大小的指標陣列儲存等待處理的 TreeNode 位址。

```c
struct TreeNode *queue[capacity];
```

透過以下變數管理 BFS 的執行狀態：

| 變數 | 用途 |
|---|---|
| front | Queue 讀取位置 |
| rear | Queue 寫入位置 |
| size | Queue 中尚未處理的節點數量 |
| currentLevelCount | 當前層尚未處理的節點數量 |
| nextLevelCount | 下一層的節點數量 |
| depth | 當前層級索引，結束後代表總層數 |

在走訪當前層的過程中，將所有非 NULL 的子節點加入 Queue，並累計下一層的節點數量。

因此，在開始處理新的一層之前，就已經知道該層所需要的記憶體大小。

### 2. Jagged Array

假設二元樹的結構如下：

```text
        3
       / \
      9   20
         /  \
        15   7
```

預期輸出：

```text
[
    [3],
    [9, 20],
    [15, 7]
]
```

由於各列的長度不一致，使用 `int **mat` 建立不規則陣列。

```text
mat
 |
 +-- mat[0] --> [3]
 |
 +-- mat[1] --> [9][20]
 |
 +-- mat[2] --> [15][7]
```

外層陣列儲存各列的起始位址，內層陣列則儲存實際的節點數值。

```c
int **mat = malloc(rows * sizeof(int *));
mat[i] = malloc(col_size[i] * sizeof(int));
```

對於 `mat[i][j]`：

- 第一個索引用於取得第 i 列的起始位址。
- 第二個索引用於存取該列中第 j 個元素。

其 Pointer Arithmetic 等價於：

```c
mat[i]    == *(mat + i)
mat[i][j] == *(*(mat + i) + j)
```

### 3. 動態記憶體配置

由於事前不知道二元樹的總深度，因此每次進入新的一層時，透過 `realloc()` 擴充外層指標陣列。

```c
int **tmp = realloc(mat, (depth + 1) * sizeof(int *));
```

再依照當前層的節點數量配置內層陣列。

```c
mat[depth] = malloc(col_size[depth] * sizeof(int));
```

此時 Queue 中的當前層節點已經依序排列，因此可以直接取得各節點的數值。

```c
for(int i = 0; i < nextLevelCount; i++)
{
    mat[depth][i] = queue[front+i]->val;
}
```

## Memory Management

### Memory Allocation

本題包含以下動態記憶體配置：

- 外層 Pointer Array。
- 各層獨立的資料陣列。
- 回傳各層大小的 returnColumnSizes 陣列。

每次呼叫 `malloc()` 或 `realloc()` 後，皆需檢查配置是否成功。

### realloc 的安全使用

避免直接將 realloc 的結果賦值給原本的指標。

```c
int **tmp = realloc(mat, new_size);

if(tmp == NULL)
{
    // Release previously allocated memory.
    return NULL;
}

mat = tmp;
```

當 realloc 失敗時，原本的記憶體仍然有效，因此使用暫存指標可以避免原始位址遺失。

### Memory Leak

Jagged Array 由多塊獨立的記憶體組成，因此必須由內而外釋放。

```c
for(int i = 0; i < depth; i++)
{
    free(mat[i]);
}

free(mat);
```

單獨呼叫 `free(mat)` 並不會釋放各個內層陣列。

當函式正常執行完畢時，動態配置的輸出資料交由呼叫端管理；只有在中途配置失敗時，才需要由函式回收先前配置的記憶體。

### Memory Lifetime

原本使用區域陣列記錄各層的大小：

```c
int col_size[2000];
```

但區域陣列的生命週期會在函式結束時終止，因此不能直接將其位址回傳。

在 BFS 完成後，依照實際深度配置所需的記憶體，並複製有效資料。

```c
int *returnCols = malloc(depth * sizeof(int));

for(int i = 0; i < depth; i++)
{
    returnCols[i] = col_size[i];
}

*returnSize = depth;
*returnColumnSizes = returnCols;
```

另外，const 只限制資料是否能被修改，並不會延長區域變數的生命週期。

## Debugging

### Off-by-one Error

第一次提交時通過 34/35 筆測資，但在具有 2000 層的單邊二元樹發生 Runtime Error。

錯誤訊息：

```text
index 2000 out of bounds for type 'int [2000]'
```

原本的設計是在當前層走訪結束後，增加 depth 並記錄下一層的大小。

```c
if(currentLevelCount == 0)
{
    depth++;
    col_size[depth] = nextLevelCount;
}
```

然而，當最後一層處理完畢時，即使不存在下一層，仍然會執行陣列寫入。

此時 depth 為 2000，而陣列的有效索引範圍為 0 至 1999。

### 修正方式

將各層大小的記錄操作移至外層 while 迴圈的開始階段。

```c
while(size != 0)
{
    col_size[depth] = nextLevelCount;

    // Allocate memory.
    // Process current level.
    // Collect next level nodes.
}
```

由於外層 while 已經確認 Queue 中仍有節點，因此只有實際存在的層級才會執行記憶體配置與大小記錄。

相較於額外加入邊界判斷，透過調整操作時序，可以直接消除產生錯誤的條件。

## Complexity Analysis

假設：

- N：二元樹的節點總數。
- H：二元樹的最大深度。
- C：固定陣列容量，本題為 2000。

| 操作 | Complexity |
|---|---|
| BFS Traversal | O(N) |
| 節點數值複製 | O(N) |
| Column Sizes 複製 | O(H) |
| 逐層 realloc | Worst Case O(H²) |
| Overall Time | Worst Case O(N + H²) |
| Auxiliary Space | O(C) |
| Output Space | O(N + H) |

由於每增加一層就呼叫一次 realloc，若每次擴充皆需要搬移原本的指標陣列，最壞情況下將產生 O(H²) 的累積搬移成本。

本次以理解資料結構與記憶體管理為主要目標，不進一步進行效能優化。

## Learning Notes

本題原先預期只是第 104 題 BFS 的延伸應用，但實際實作過程中，接觸了更多 C 語言的記憶體管理觀念。

- BFS Level Order Traversal
- Jagged Array
- Double Pointer
- Pointer Arithmetic
- Dynamic Memory Allocation
- realloc
- Memory Lifetime
- Memory Ownership
- Memory Leak
- Off-by-one Error

核心 BFS 與 Jagged Array 的配置策略由自己推導，重複性的記憶體配置失敗處理則由 AI 協助補齊。

本題最重要的收穫，除了理解如何建立不規則陣列，也在於理解操作時序與變數狀態之間的關係。

有時候程式的複雜度並不是來自演算法本身，而是來自操作時機的安排。透過重新安排操作順序，可以減少不必要的邊界判斷。

本次提交已通過所有 LeetCode 測資，但尚未針對記憶體配置失敗進行 Fault Injection 測試。

以理解程式運作為主要目標，而非單純追求 Runtime 與 Memory 的排名。