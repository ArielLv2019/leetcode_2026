结合你当前在 Two Sum 编辑器里看到的题面与函数签名（`vector<int> twoSum(vector<int>& nums, int target)`），下面给出该题 **3 个最有代表性的 C++ 解法**（按刷题与面试实用性排序）。

---

### 1. 最优推荐：单遍哈希表（One-Pass Hash Map）

利用刚才提到的移项思路：遍历当前元素 `nums[i]` 时，直接计算所需的补数 `diff = target - nums[i]`，去哈希表里查是否已经出现过；没找到再把 `nums[i] -> i` 存入表。

* **优点**：只需遍历一次数组，**平均时间复杂度 $O(n)$**，**空间复杂度 $O(n)$**，也是面试最标准的解法。
* **细节**：在将 `nums[i]` 插入哈希表**之前**先查找 `diff`，可以自然避免把同一个元素用两次（如 `target = 6`、`nums[i] = 3` 且只有一个 `3` 的情况）。

```cpp
#include <vector>
#include <unordered_map>

class Solution {
public:
    vector<int> twoSum(vector<int> & nums, int target){
        unordered_map<int, int> seen;

        for (int i = 0; i < static_cast<int>(nums.size()); ++i){
            int complement = target - nums[i];
            auto it = seen.find(target - nums[i]);
            if(it != seen.end()){
                return {it->seconde, i};
            }
            seen.try_emplace(nums[i], i);
        }

        return {};
    }
};

```

---

### 2. 经典备选：两遍哈希表（Two-Pass Hash Map） ----> Can ignore this method.

第一遍先建立 `值 -> 下标` 的映射表，第二遍再逐个查找 `target - nums[i]` 是否存在于哈希表中（注意排除自己 `it->second != i`）。

* **优点**：逻辑拆得非常清楚，先建表、再查询，适合刚接触哈希映射时梳理思路。
* **缺点**：需要遍历两遍数组，且如果存在重复元素，后出现的下标会覆盖前面的映射（不过题目保证有唯一有效答案，通常仍能找到合法下标对）。时间复杂度平均 **$O(n)$**，空间复杂度 **$O(n)$**。

```cpp
#include <unordered_map>
#include <vector>

class Solution {
public:
    std::vector<int> twoSum(std::vector<int>& nums, int target) {
        std::unordered_map<int, int> index_map;
        index_map.reserve(nums.size());

        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            index_map[nums[i]] = i;
        }

        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            int complement = target - nums[i];
            auto it = index_map.find(complement);
            if (it != index_map.end() && it->second != i) {
                return {i, it->second};
            }
        }

        return {};
    }
};

```

---

### 3. 排序 + 双指针（Sorted + Two Pointers，需保留原下标）

如果把元素和原始下标一起打包成 `(值, 原下标)` 后按值排序，就可以用左右双指针向中间逼近求和。

* **优点**：不需要哈希表查找，**时间复杂度 $O(n \log n)$**（排序主导），**空间复杂度 $O(n)$**（需要额外数组保存配对和原下标）。
* **注意**：**Two Sum** 要求返回的是**原数组中的下标**，不能直接对 `nums` 原地排序后返回排序后的下标，因此必须先记录原始索引；这也是为什么多数情况下哈希表法比双指针法更直接。

```cpp
#include <algorithm>
#include <vector>
#include <utility>

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        int n = static_cast<int>(nums.size());
        std::vector<std::pair<int, int>> indexed_nums;
        indexed_nums.reserve(n);
        
        for(int i = 0; i < n; ++i){
            indexed_nums.emplace_back(nums[i], i);
        }

        std::sort(indexed_nums.begin(), indexed_nums.end(),
                  [](const auto& a, const auto& b){return a.first < b.first;});

        int left = 0;
        int right = n - 1;
        while(left < right){
            long long sum = indexed_nums[left].first + indexed_nums[right].first;
            if (sum == target){
                int idx1 = indexed_nums[left].second;
                int idx2 = indexed_nums[right].second;
                return idx1 < idx2 ? std::vector<int>{idx1, idx2} :
                                     std::vector<int>{idx2, idx1};
            }
            if (sum > target){
                --right;
                continue;
            }
            ++left;
        }

        return {};
    }
};

```

---

### 三种写法对比

| 解法 | 时间复杂度 | 空间复杂度 | 适用场景与特点 |
| --- | --- | --- | --- |
| **1. 单遍哈希表** | 平均 **$O(n)$** | **$O(n)$** | **首选**；一次遍历完成查找与插入，代码紧凑 |
| **2. 两遍哈希表** | 平均 **$O(n)$** | **$O(n)$** | 建表与查询分离，思路直观，适合入门理解 |
| **3. 排序 + 双指针** | **$O(n \log n)$** | **$O(n)$** | 需绑定原下标；更适合作为后续“有序数组两数之和 / 三数之和”的铺垫 |


## 下面给出 **Two Sum** 在 Python 中的几种常见解法（对应 NeetCode 题目签名 `def twoSum(self, nums: List[int], target: int) -> List[int]:`）。

---

### 1. 最优推荐：单遍哈希字典（One-Pass Hash Map）

利用移项思路 `complement = target - num`：遍历 `nums` 时，先查所需的 `complement` 是否已经存在于字典 `seen` 中；若存在，直接返回 `[seen[complement], i]`；否则将当前 `num` 及其下标 `i` 记录进 `seen`。

* **优点**：只需遍历一次数组，**平均时间复杂度 $O(n)$**，**空间复杂度 $O(n)$**，是最推荐的刷题与面试写法。
* **细节**：先查后存，自然避免了将同一个元素重复使用两次。

```python
class Solution:
    def twoSum(self, nums: list[int], target: int) -> list[int]:
        index_map: dict[int, int] = {}

        for i, num in enumerate(nums):
            complement = target - num
            if complement in index_map:
                return [index_map[complement], i]
            index_map[num] = i

        return []
        
```

---

### 2. 两遍哈希字典（Two-Pass Hash Map）

第一遍先将所有元素映射为 `{值: 下标}`，第二遍再遍历寻找 `target - num`（同时确保下标不同）。

* **优点**：先建索引表、再查询，结构直观。
* **缺点**：需要遍历两次；若存在重复值，后出现的下标会覆盖早出现的下标（在“保证有唯一解”的题目里通常不影响找到合法答案）。时间复杂度平均 **$O(n)$**，空间复杂度 **$O(n)$**。

```python
class Solution:
    def twoSum(self, nums: list[int], target: int) -> list[int]:
        index_map: dict[int, int] = {}

        for i, num in enumerate(nums):
            index_map[num] = i

        for i, num in enumerate(nums):
            complement = target - num
            if complement in index_map and i != index_map[complement]:
                return [i, index_map[complement]]

        return []
        
```

---

### 3. 排序 + 双指针（保留原始下标）

如果把 `(值, 原下标)` 打包后按值排序，再用左右双指针向中间收缩查找：

* **时间复杂度**：**$O(n \log n)$**（排序占主导）
* **空间复杂度**：**$O(n)$**（需要额外存储配对后的数组）

```python
class Solution:
    def twoSum(self, nums: list[int], target: int) -> list[int]:
        idx_nums = sorted((num, i) for i, num in enumerate(nums))
        indexed_n= sorted((num, i) for i, num in enumerate(nums))

        left, right = 0, len(idx_nums) - 1
        while left < right:
            left_num, left_idx = idx_nums[left]
            right_num, right_dix = idx_nums[right]
            cur_sum = left_num + right_num

            if cur_sum == target:
                return [left_idx, right_dix] if left_idx < right_dix else [right_dix, left_idx]
            if cur_sum < target:
                left += 1
            else:
                right -= 1

        return []

```

---

### 总结建议

* **日常刷题与面试**：优先写 **单遍哈希字典**（`enumerate` + `complement in seen`），代码最干净、平均时间 **$O(n)$**。
* **后续迁移**：如果遇到“数组已升序”或需要求所有组合（如 **3Sum**），双指针思路会变得非常顺手。