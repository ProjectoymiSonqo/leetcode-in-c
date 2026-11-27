# 104. Maximum Depth of Binary Tree

## 題目描述

給定一個二元樹（Binary Tree）的根節點 `root`，找出此二元樹的最大深度。

最大深度定義為從根節點到最遠葉節點的路徑上所包含的節點數量。

若 `root == NULL`，則回傳 0。

## 解題目標

本題除了求得二元樹的最大深度，也希望藉由兩種不同的解法，建立對以下觀念的理解：

- DFS（Depth-First Search）
- BFS（Breadth-First Search）
- Recursion 與 Call Stack
- Queue 的建立與管理
- Pointer Array 與記憶體配置

## 方法一：DFS（深度優先搜尋）

### 設計思路

將每一個節點視為一棵獨立子樹的根節點。

透過遞迴分別取得左子樹與右子樹的最大深度，選擇其中較大的數值，再加上當前節點本身的深度。

當節點為 `NULL` 時，回傳 0，作為遞迴的終止條件。

### 執行流程

1. 判斷當前節點是否為 `NULL`。
2. 透過遞迴取得左子樹的最大深度。
3. 透過遞迴取得右子樹的最大深度。
4. 比較左右子樹的深度。
5. 將較大的深度加 1 後回傳。

### 觀念理解

遞迴過程中，每一次函式呼叫都有各自的區域變數與執行狀態。

當函式呼叫下一層函式時，尚未完成的工作會透過 Call Stack 保存，等待下一層函式回傳後繼續執行。

因此，不需要額外建立變數來記錄尚未走訪的分支，Call Stack 本身便具備保存執行狀態的能力。

## 方法二：BFS（廣度優先搜尋）

### 設計思路

與 DFS 不同，BFS 採用逐層走訪的方式處理二元樹。

透過 Queue 保存尚未處理的節點，並利用兩個計數器分別記錄當前層剩餘的節點數量，以及下一層累計的節點數量。

每當當前層的所有節點皆處理完畢，便將深度加 1。

### Queue 設計

使用 Pointer Array 建立固定容量的 Linear Queue。

```c
#define capacity 10000

struct TreeNode *queue[capacity];
```

Queue 僅儲存既有節點的記憶體位址，因此不需要重新配置 TreeNode，也不需要複製節點內容。

透過 `front` 與 `rear` 的移動管理有效資料範圍，不需要在 Dequeue 時刪除資料或搬移陣列內容。

### 狀態變數定義

| Variable | Description |
|---|---|
| `front` | 下一個待處理節點的位置 |
| `rear` | 下一個可寫入資料的位置 |
| `size` | Queue 中尚未處理的節點數量 |
| `currentLevelCount` | 當前層剩餘的節點數量 |
| `nextLevelCount` | 下一層累計的節點數量 |
| `depth` | 已完成走訪的層數 |

### 執行流程

1. 判斷根節點是否為 `NULL`。
2. 將根節點放入 Queue。
3. 將 `nextLevelCount` 轉移至 `currentLevelCount`，並清除 `nextLevelCount`。
4. 依序處理當前層的所有節點。
5. 若節點具有左子節點或右子節點，將其加入 Queue，並增加 `nextLevelCount`。
6. 完成當前節點的處理後，移動 `front`，並減少 `size` 與 `currentLevelCount`。
7. 當 `currentLevelCount` 歸零時，代表當前層已完成走訪，將 `depth` 加 1。
8. 重複上述流程，直到 Queue 清空。
9. 回傳 `depth`。

### 設計過程中的問題

最初嘗試透過 Queue 的 `size` 變化判斷是否進入下一層。

然而，Queue 的大小會同時受到 Enqueue 與 Dequeue 影響，因此無法直接反映層級的變化，也可能在同一層中重複增加深度。

最後改為透過 `currentLevelCount` 判斷當前層是否完成，使深度的更新條件與分層邏輯一致。

```c
currentLevelCount--;

if(currentLevelCount == 0)
    depth++;
```

## 複雜度分析

| Method | Time Complexity | Space Complexity |
|---|---|---|
| DFS | O(n) | O(h) |
| BFS | O(n) | O(capacity) |

- `n`：二元樹的節點總數。
- `h`：二元樹的最大深度。
- `capacity`：目前 Linear Queue 的固定容量。

兩種方法皆只需要走訪每個節點一次。

目前 BFS 使用固定容量的 Pointer Array，在 64-bit 環境下，10000 個 Pointer 約占用 80 KB 的空間。若移植至嵌入式系統，需要額外考慮 Stack 容量。

## Submission Result — BFS

- Status：Accepted
- Test Cases：40 / 40
- Runtime：0 ms
- Runtime Beats：100.00%
- Memory：13.90 MB
- Memory Beats：98.07%

## 學習心得

透過這道題目，理解了 DFS 與 BFS 不只是節點走訪順序的差異，更重要的是兩者保存待處理工作與執行狀態的方式不同。

DFS 透過 Call Stack 保存尚未完成的工作，而 BFS 則透過 Queue 保存尚未處理的節點。

在 BFS 的實作過程中，刻意保留具有明確意義的狀態變數，即使部分變數可以透過其他變數推導取得。

現階段優先建立清楚且可驗證的系統模型，而不是追求最少的程式碼或變數數量。

待系統正確運作後，再透過 Refactoring 減少冗餘的狀態與判斷。

## Future Improvements

- 嘗試使用 `rear - front` 取代 `size`。
- 精簡層級計數與深度更新的邏輯。
- 嘗試使用顯式 Stack 實作非遞迴 DFS。
- 將 DFS 與 BFS 應用至其他資料結構，例如二維矩陣與 Graph。
