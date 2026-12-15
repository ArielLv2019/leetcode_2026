当前页面上的题目是 **3Sum**（三数之和，在 [NeetCode](https://neetcode.io/problems/three-integer-sum/question?list=blind75) 上属于 Blind 75 列表）：给定整数数组 `nums`，找出所有满足 `nums[i] + nums[j] + nums[k] == 0` 且下标 `i, j, k` 互不相同的三元组，结果中不能包含重复三元组。

### 核心思路（排序 + 固定一个数 + 相向双指针）

1. **先排序**：将 `nums` 升序排列。排序后不仅方便用双指针调整和的大小，还能让相同的元素挨在一起，方便跳过重复组合。
2. **外层枚举第一个数 `i**`：
* 若 `nums[i] > 0`，由于数组已升序，后面不可能再凑出和为 `0` 的三元组，可直接提前 `break`。
* 若 `i > 0` 且 `nums[i] == nums[i - 1]`，跳过当前的 `i`，避免出现重复的第一个数。


3. **内层相向双指针找另外两个数**：
* 设 `left = i + 1`、`right = n - 1`，目标和为 `target = -nums[i]`。
* 计算 `s = nums[left] + nums[right]`：
* `s < target`：和偏小，`left++`。
* `s > target`：和偏大，`right--`。
* `s == target`：记录 `[nums[i], nums[left], nums[right]]`，随后让 `left` 和 `right` 分别跳过所有紧邻的重复值，再继续向中间移动。



---

### C++ 参考代码

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> threeSum(vector<int> & nums){
        size_t n = nums.size();
        if(n < 3){
            return {};
        }

        sort(nums.begin(), nums.end());
        vector<vector<int>> res;
        
        for(size_t i = 0; i + 2 < n; ++i){
            if(nums[i] > 0){
                break;
            }

            // 去重
            if(i > 0 && nums[i] == nums[i-1]){
                continue;
            }

            size_t left = i + 1, right = n - 1;
            int target = -nums[i];
            while(left < right){
                int sum = nums[left] + nums[right];
                if(sum < target){
                    ++left;
                    continue;
                }

                if(sum > target){
                    --right;
                    continue;
                }

                res.emplace_back(vector<int>({nums[i], nums[left], nums[right]}));
                //去重
                while(left < right && nums[left] == nums[left+1]){
                    ++left;
                }
                while(left < right && nums[right] == nums[right-1]){
                    --right;
                }
                ++left;
                --right;
            }
        }

        return res;
    }
};

```

---

### Python 参考代码

```python
class Solution:
    def threeSum(self, nums: list[int]) -> list[list[int]]:
        n = len(nums)

        if n < 3:
            return []

        nums.sort()
        res: list[list[int]] = []
        for i in range(max(0, n-2)):
            if nums[i] > 0:
                break

            # 去重
            if i > 0 and nums[i] == nums[i-1]:
                continue

            target = -nums[i]
            left, right = i+1, n-1
            while left < right:
                sum: int = nums[left] + nums[right]
                if sum < target:
                    left += 1
                    continue

                if sum > target:
                    right -= 1
                    continue

                res.append([nums[i], nums[left], nums[right]])
                while left < right and nums[left] == nums[left+1]:
                    left += 1
                while left < right and nums[right] == nums[right-1]:
                    right -= 1

                left += 1
                right -= 1

        return res
```

---

### 复杂度与去重细节

* **时间复杂度**：O(n^2)。排序耗时 O(n log n)，外层循环最多执行 n 次，内层双指针单次扫描为 O(n)，整体为 O(n^2)。
* **空间复杂度**：计入输出数组之外的辅助空间，排序通常为 O(log n) 到 O(n)（如 Python 的 Timsort 最坏 O(n) 辅助空间，C++ `std::sort` 通常为 O(log n) 栈空间），双指针本身只用常数级变量。
* **去重为什么不能漏**：不仅外层 `i` 要去重，找到合法三元组后 `left` 和 `right` 也必须跳过重复元素；否则像 `[-2, 0, 0, 2, 2]` 这样的数组会产生重复三元组 `[-2, 0, 2]`。


在 [3Sum](https://neetcode.io/problems/three-integer-sum/question?list=blind75) 中使用哈希表解法，核心思路是**先排序，再固定第一个数 `nums[i]`，把剩下的问题转化为 `i + 1` 之后的两数之和（目标值为 `-nums[i]`）**。

内层循环遍历 `j` 时，用一个集合 `seen` 记录已经扫过的 `nums[k]`（`i < k < j`），检查 `complement = -nums[i] - nums[j]` 是否在 `seen` 中。

---

### Python 参考代码

```python
from typing import List, Set, Tuple


class Solution:
    def threeSum(self, nums: List[int]) -> List[List[int]]:
        nums.sort()
        n = len(nums)
        res: List[List[int]] = []
        found: Set[Tuple[int, int, int]] = set()

        for i in range(n - 2):
            if nums[i] > 0:
                break
            if i > 0 and nums[i] == nums[i - 1]:
                continue

            target = -nums[i]
            seen = set()

            for j in range(i + 1, n):
                complement = target - nums[j]
                if complement in seen:
                    triplet = (nums[i], complement, nums[j])
                    if triplet not in found:
                        found.add(triplet)
                        res.append([nums[i], complement, nums[j]])
                seen.add(nums[j])

        return res

```

---

### C++ 参考代码

```cpp
#include <algorithm>
#include <set>
#include <tuple>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        vector<vector<int>> res;
        int n = static_cast<int>(nums.size());
        if (n < 3) {
            return res;
        }

        sort(nums.begin(), nums.end());
        set<tuple<int, int, int>> found;

        for (int i = 0; i < n - 2; ++i) {
            if (nums[i] > 0) {
                break;
            }
            if (i > 0 && nums[i] == nums[i - 1]) {
                continue;
            }

            int target = -nums[i];
            unordered_set<int> seen;

            for (int j = i + 1; j < n; ++j) {
                int complement = target - nums[j];
                if (seen.count(complement)) {
                    tuple<int, int, int> triplet = {nums[i], complement, nums[j]};
                    if (found.insert(triplet).second) {
                        res.push_back({nums[i], complement, nums[j]});
                    }
                }
                seen.insert(nums[j]);
            }
        }

        return res;
    }
};

```

---

### 去重细节（哈希法最容易踩坑的地方）

1. **为什么还要先排序？**
* 排序后 `nums[i] <= complement <= nums[j]` 成立，三元组 `(nums[i], complement, nums[j])` 天然有序，不会出现同一组数以不同顺序（如 `[-1, 0, 1]` 和 `[0, -1, 1]`）反复入队。
* 同时外层可以直接用 `if (nums[i] > 0) break;` 剪枝，也能方便地用 `nums[i] == nums[i - 1]` 跳过重复的第一个数。


2. **为什么内层不能只靠“跳过相同的 `nums[j]`”来去重？**
* 假设子数组里有 `[0, 0, 0]` 且 `target = 0`：
* `j = 1`（`nums[j] = 0`）：此时 `seen` 为空，把 `0` 加入 `seen`。
* `j = 2`（`nums[j] = 0`）：`complement = 0` 已在 `seen` 中，找到 `(0, 0, 0)`。


* 如果你在 `j = 2` 时直接跳过“和前一个 `nums[j]` 相等”的情况，就可能漏掉合法解 `[0, 0, 0]`；反过来，如果不加 `found` 集合记录，遇到 `[0, 0, 0, 0]` 时 `j = 2` 和 `j = 3` 都会命中 `complement = 0`，导致 `[0, 0, 0]` 被重复添加。
* 因此，**用 `found`（元组集合）做最终三元组去重**是最稳妥、最不容易写错的。


3. **先查 `seen` 再 `seen.add(nums[j])` 的顺序不能反**：
* 必须先检查 `complement` 是否在**之前**的元素中出现过，再把当前 `nums[j]` 放进 `seen`，否则会把同一个下标 `j` 的元素用两次（比如当 `nums[j] == 0` 且 `target == 0` 时，第一个 `0` 还没遇到第二个 `0` 就会误以为凑齐了一对）。