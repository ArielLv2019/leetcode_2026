当前页面对应的题目是 [Container With Most Water](https://neetcode.io/problems/max-water-container/question?list=blind75)（盛最多水的容器）。给定数组 `heights`，选择下标 $i$ 和 $j$（$i < j$），盛水量由短板高度和间距决定：

$$\text{area}(i, j) = (j - i) \times \min(\text{heights}[i], \text{heights}[j])$$

在题目约束 $2 \le \text{heights.length} \le 100,000$ 下，最推荐 **双指针法（贪心收缩）**，时间复杂度 $O(n)$、空间复杂度 $O(1)$；
**暴力枚举** 仅适合理解题意或极小数据规模（$O(n^2)$）；
此外还可以从 **按高度降序扫描 / 维护最大前缀与后缀高度** 的角度做等价推导或剪枝优化。

---

### 方法一：双指针法（最优解，$O(n)$ 时间，$O(1)$ 空间）

将左指针 `left = 0` 放在最左侧，右指针 `right = n - 1` 放在最右侧。每一步计算当前容量并更新最大值，然后将**高度较小**的那一侧指针向内移动。

**为什么只移动较短的一侧？**
假设 `heights[left] < heights[right]`，当前宽度为 `right - left`。如果固定 `left` 并将 `right` 左移，新宽度一定变小，而新高度受限于 $\min(\text{heights}[\text{left}], \text{heights}[\text{right}'])$，最大不会超过当前的 `heights[left]`。因此，以 `left` 为左边界且宽度更小的任何组合，面积都不可能超过当前已经算出的面积，`left` 可以安全舍弃。

#### Python 实现

```python
from typing import List


class Solution:
    def maxArea(self, heights: List[int]) -> int:
        left, right = 0, len(heights) - 1
        max_water = 0

        while left < right:
            width = right - left
            if heights[left] < heights[right]:
                max_water = max(max_water, width * heights[left])
                left += 1
            else:
                max_water = max(max_water, width * heights[right])
                right -= 1

        return max_water

```

#### C++ 实现

```cpp
#include <algorithm>
#include <vector>

class Solution {
public:
    int maxArea(vector<int>& heights) {
        int left = 0;
        int right = static_cast<int>(heights.size()) - 1;
        int maxWater = 0;

        while(left < right){
            /*
            maxWater = max(maxWater, min(heights[left], heights[right]) * (right - left));
            if(heights[left] < heights[right]){
                ++left;
            } else {
                --right;
            }
            */

            if(heights[left] < heights[right]){
                maxWater = max(maxWater, heights[left] * (right - left));
                ++left;
            } else {
                maxWater = max(maxWater, heights[right] * (right - left));
                --right;
            }
        }
        return maxWater;
    }
};


```

#### 双指针法带剪枝的进阶写法

当移动较小指针后，若新位置的柱子高度**不大于**刚刚被移走的柱子高度，宽度变小且高度未增加，面积必然更小，可以直接跳过该位置继续向内收缩。

```python
from typing import List


class SolutionPruned:
    def maxArea(self, heights: List[int]) -> int:
        left, right = 0, len(heights) - 1
        max_water = 0

        while left < right:
            h_left, h_right = heights[left], heights[right]
            if h_left < h_right:
                max_water = max(max_water, (right - left) * h_left)
                left += 1
                while left < right and heights[left] <= h_left:
                    left += 1
            else:
                max_water = max(max_water, (right - left) * h_right)
                right -= 1
                while left < right and heights[right] <= h_right:
                    right -= 1

        return max_water

```

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int maxArea(vector<int>& heights) {
        int left = 0;
        int right = static_cast<int>(heights.size()) - 1;
        int maxWater = 0;

        while(left < right){
            int hLeft = heights[left];
            int hRight = heights[right];
            if(hLeft < hRight){
                maxWater = max(maxWater, hLeft * (right - left));
                ++left;
                // 减枝
                while(left < right && heights[left] == hLeft){
                    ++left;
                }
            } else {
                maxWater = max(maxWater, hRight * (right - left));
                --right;
                // 减枝
                while(left < right && heights[right] == hRight){
                    --right;
                }
            }
        }
        return maxWater;
    }
};


```

---

### 方法二：暴力枚举法（$O(n^2)$ 时间，$O(1)$ 空间）

枚举所有满足 $0 \le i < j < n$ 的下标对 $(i, j)$，逐一计算容量并取最大值。逻辑最直观，但当 $n = 100,000$ 时运算量约为 $5 \times 10^9$ 次，会超时（TLE）。

#### Python 实现

```python
from typing import List


class SolutionBruteForce:
    def maxArea(self, heights: List[int]) -> int:
        n = len(heights)
        max_water = 0

        for i in range(n):
            for j in range(i + 1, n):
                area = (j - i) * min(heights[i], heights[j])
                if area > max_water:
                    max_water = area

        return max_water

```

#### C++ 实现

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class SolutionBruteForce {
public:
    int maxArea(vector<int>& heights) {
        int n = static_cast<int>(heights.size());
        int maxWater = 0;

        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                int area = (j - i) * min(heights[i], heights[j]);
                maxWater = max(maxWater, area);
            }
        }

        return maxWater;
    }
};

```

---

### 方法三：按高度降序 + 维护边界索引（$O(n \log n)$ 时间，$O(n)$ 空间）

双指针法是从“最宽”向内逼近；另一种思路是将 `(height, index)` 按高度从高到低排序，并动态维护已出现柱子的**最左下标 `min_idx**` 和**最右下标 `max_idx**`。

当处理当前高度 `h` 所在的下标 `idx` 时，之前访问过的所有柱子高度都大于等于 `h`，因此 `h` 就是当前组合的短板高度，能形成的最大宽度是 `max(abs(idx - min_idx), abs(max_idx - idx))`。

#### Python 实现

```python
from typing import List


class SolutionByHeight:
    def maxArea(self, heights: List[int]) -> int:
        # 按高度降序排列
        indexed = sorted(enumerate(heights), key=lambda x: x[1], reverse=True)

        min_idx = max_idx = indexed[0][0]
        max_water = 0

        for idx, h in indexed[1:]:
            width = max(abs(idx - min_idx), abs(max_idx - idx))
            max_water = max(max_water, width * h)
            min_idx = min(min_idx, idx)
            max_idx = max(max_idx, idx)

        return max_water

```

#### C++ 实现

```cpp
#include <algorithm>
#include <cstdlib>
#include <utility>
#include <vector>

using namespace std;

class SolutionByHeight {
public:
    int maxArea(vector<int>& heights) {
        int n = static_cast<int>(heights.size());
        vector<pair<int, int>> items;
        items.reserve(n);
        for (int i = 0; i < n; ++i) {
            items.emplace_back(heights[i], i);
        }

        sort(items.begin(), items.end(), [](const auto& a, const auto& b) {
            if (a.first != b.first) return a.first > b.first;
            return a.second < b.second;
        });

        int minIdx = items[0].second;
        int maxIdx = items[0].second;
        int maxWater = 0;

        for (int k = 1; k < n; ++k) {
            int h = items[k].first;
            int idx = items[k].second;
            int width = max(abs(idx - minIdx), abs(maxIdx - idx));
            maxWater = max(maxWater, width * h);
            minIdx = min(minIdx, idx);
            maxIdx = max(maxIdx, idx);
        }

        return maxWater;
    }
};

```

---

### 方案对比

| 方法 | 时间复杂度 | 空间复杂度 | 适用场景 |
| --- | --- | --- | --- |
| **双指针法** | $O(n)$ | $O(1)$ | 面试首选，满足 $n \le 100,000$ 的最优解 |
| **双指针 + 跳过较矮柱子** | $O(n)$ | $O(1)$ | 存在大量连续较矮柱子时可减少部分循环次数 |
| **暴力枚举法** | $O(n^2)$ | $O(1)$ | 仅适合验证逻辑或极小数组，大数据会超时 |
| **按高度降序 + 边界维护** | $O(n \log n)$ | $O(n)$ | 另一种贪心视角，但时间和空间均逊于双指针 |

---

### 双指针法手动推演步骤

1. **初始化左右边界:**
设 `left = 0`、`right = len(heights) - 1`、`max_water = 0`。以示例 `heights = [1, 7, 2, 5, 4, 7, 3, 6]` 为例，初始 `left = 0`（高度 `1`），`right = 7`（高度 `6`）。


2. **计算当前容器容量:**
当前宽度为 `right - left = 7 - 0 = 7`，短板高度为 `min(1, 6) = 1`，面积为 `7 * 1 = 7`，更新 `max_water = 7`。


3. **向内移动较短一侧的指针:**
因为 `heights[0] < heights[7]`，将 `left` 右移到 `1`（高度 `7`）。下一轮宽度为 `6`，短板为 `min(7, 6) = 6`，面积为 `6 * 6 = 36`，更新 `max_water = 36`。


4. **循环直至两指针相遇:**
重复计算容量并移动较短指针，直到 `left >= right` 结束循环，返回 `max_water`。