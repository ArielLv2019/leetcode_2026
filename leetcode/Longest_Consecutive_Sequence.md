针对当前页面上的 [Longest Consecutive Sequence](https://neetcode.io/problems/longest-consecutive-sequence/question?list=blind75)（最长连续序列，C++ 编辑器），题目要求在 **O(n)** 时间内求出最长连续整数序列的长度。

下面给出工程与面试中最具代表性的 **3 个最优解**（按推荐度排序）：

---

### 1. 哈希集合 + 序列起点剪枝（最推荐 / 面试首选）

**核心思路**：把数组存入 `unordered_set` 去重并实现平均 O(1) 查询。遍历集合时，**仅当 `num - 1` 不存在时**，才把 `num` 当作连续序列的起点向后 `while (num + len)` 扩展。这样每个元素最多被访问两次，避免重复计算。

```cpp
#include <algorithm>
#include <vector>
#include <unordered_set>

using namespace std;

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> num_set(nums.begin(), nums.end());
        int longest = 0;

        for(int num : num_set){
            // 仅当 num - 1 不存在时，num 才是连续序列的起点
            if(num_set.find(num - 1) == num_set.end()){
                int current = num;
                int curLen = 1;

                while(num_set.find(current + 1) != num_set.end()){
                    ++current;
                    ++curLen;
                }

                longest = max(longest, curLen);
            }
        }
        return longest;
    }
};

```

```python
class Solution:
    def longestConsecutive(self, nums: list[int]) -> int:
        num_sets = set(nums)
        res = 0
        for num in num_sets:
            # 仅当 num - 1 不存在时，num 才是连续序列的起点
            if num -1 not in num_sets:
                curNum = num
                curLen = 1

                while curNum + 1 in num_sets:
                    curNum += 1
                    curLen += 1

                res = max(res, curLen)

        return res
```

* **时间复杂度**：平均 O(n)（最坏哈希冲突下退化为 O(n^2)）
* **空间复杂度**：O(n)
* **优点**：逻辑最干净、常数小、不易写错。

---

### 2. 哈希表边界动态规划（单次遍历 / 区间合并）

**核心思路**：用 `unordered_map<int, int> len_map` 记录**某个数字所在的连续区间长度**。遍历 `nums` 时若未见过 `x`，令 `left = len_map[x - 1]`、`right = len_map[x + 1]`，`cur_len = left + right + 1`，随后只需更新新区间两个端点 `x - left` 和 `x + right` 的长度即可。

```cpp
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_map<int, int> len_map;
        int longest = 0;

        for (int num : nums) {
            if (len_map.count(num)) continue;

            int left = len_map.count(num - 1) ? len_map[num - 1] : 0;
            int right = len_map.count(num + 1) ? len_map[num + 1] : 0;
            int cur_len = left + right + 1;

            len_map[num] = cur_len;
            len_map[num - left] = cur_len;
            len_map[num + right] = cur_len;

            longest = max(longest, cur_len);
        }
        return longest;
    }
};

```

* **时间复杂度**：平均 O(n)
* **空间复杂度**：O(n)
* **优点**：只需遍历原数组一次；缺点是哈希表开销比 `unordered_set` 略大，且端点维护要细心。

---

### 3. 并查集 Union-Find（契合标签 / 扩展思路）

**核心思路**：题目 Topics 里包含 [Union Find](https://neetcode.io/practice/problem-list/union-find)。把每个数值映射到连通分量并维护集合大小 `sz`；遇到 `num` 时，若 `num - 1` 或 `num + 1` 已存在，则合并它们并更新最大分量大小。

```cpp
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        if (nums.empty()) return 0;

        unordered_map<int, int> parent;
        unordered_map<int, int> sz;

        auto find = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]];
                x = parent[x];
            }
            return x;
        };

        auto unite = [&](int a, int b) {
            int ra = find(a), rb = find(b);
            if (ra == rb) return;
            if (sz[ra] < sz[rb]) swap(ra, rb);
            parent[rb] = ra;
            sz[ra] += sz[rb];
        };

        int longest = 1;
        for (int num : nums) {
            if (parent.count(num)) continue;
            parent[num] = num;
            sz[num] = 1;

            if (parent.count(num - 1)) unite(num, num - 1);
            if (parent.count(num + 1)) unite(num, num + 1);

            longest = max(longest, sz[find(num)]);
        }
        return longest;
    }
};

```

* **时间复杂度**：平均 O(n * alpha(n))，近似 O(n)
* **空间复杂度**：O(n)
* **优点**：适合顺带考察连通性建模；缺点是代码最长、常数最大，通常不如方案 1。

---

### 快速对比

| 方案 | 推荐场景 | 关键细节 |
| --- | --- | --- |
| 哈希集合 + 起点剪枝 | 日常刷题 / 面试首选 | 务必用 `num_set` 遍历而非 `nums`（去重防重复计数） |
| 哈希表边界 DP | 强调流式/单遍扫描 | 仅更新 `num - left` 与 `num + right` 两端 |
| 并查集 | 扩展讨论 / 图论视角 | 需先判空，注意去重跳过已插入元素 |
