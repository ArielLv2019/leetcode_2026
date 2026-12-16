你在当前页面看到的题目是 [Best Time to Buy and Sell Stock](https://neetcode.io/problems/buy-and-sell-crypto/question?list=blind75)（买卖股票/NeetCoin 的最佳时机）。核心目标是：给定数组 `prices`，只能**买入一次、卖出一次**（且卖出必须在买入之后），返回能获得的最大利润；若无法盈利则返回 `0`。

下面给出该题的**所有主要解法**（从暴力枚举到最优一次遍历，以及延伸的双指针/Kadane 最大子数组和思路），并提供 **Python** 和 **C++** 的完整实现。

---

### 方法一：一次遍历 / 贪心（最优解）

**核心思想**：把每天的价格 `prices[i]` 当作**卖出价格**，同时维护该天**左侧的最低买入价格** `buy_price`（即前缀最小值）。每天计算 `prices[i] - buy_price` 更新最大利润，再用 `prices[i]` 更新 `buy_price`。

* **时间复杂度**：$O(n)$，只需遍历数组一次。
* **空间复杂度**：$O(1)$，只使用常数级变量。

#### Python

```python
from typing import List


class Solution:

    def maxProfit(self, prices: List[int]) -> int:
        res = 0
        buy_price = prices[0]

        for i in range(1, len(prices)):
            res = max(res, prices[i] - buy_price)
            buy_price = min(buy_price, prices[i])

        return res

```

#### C++

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int res = 0;
        int buyPrice = prices[0];

        for (int i = 1; i < static_cast<int>(prices.size()); ++i) {
            res = max(res, prices[i] - buyPrice);
            buyPrice = min(buyPrice, prices[i]);
        }

        return res;
    }
};

```

---

### 方法二：双指针（滑动窗口）

**核心思想**：使用左指针 `l` 表示买入日，右指针 `r` 表示卖出日。初始 `l = 0, r = 1`：

* 若 `prices[l] < prices[r]`，说明当前交易有利润，更新最大利润并让 `r` 右移寻找更高卖点；
* 若 `prices[l] >= prices[r]`，说明出现了更低的买入价，直接把 `l` 移动到 `r`，再让 `r` 右移。
* **时间复杂度**：$O(n)$
* **空间复杂度**：$O(1)$

#### Python

```python
from typing import List
class Solution:
    def maxProfit(self, prices: List[int]) -> int:
        l = 0
        max_profit = 0
        for r in range(1, len(prices)):
            # 卖
            if prices[r] > prices[l]:
                max_profit = max(max_profit, prices[r] - prices[l])
            else: # 有更低的价格，买
                l = r

        return max_profit

```

#### C++

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int left = 0;
        int res = 0;
        for(int right = 1; right < static_cast<int>(prices.size()); ++right){
            if(prices[right] > prices[left]){
                res = max(res, prices[right] - prices[left]);
            } else {
                left = right;
            }
        }
        return res;
    }
};

```

---

### 方法三：动态规划 / 最大子数组和（Kadane 思想）

**核心思想**：相邻两天的价格差 `diff[i] = prices[i] - prices[i - 1]` 构成差值数组。从第 `a` 天买入到第 `b` 天卖出的总利润，等于 `diff[a + 1] + ... + diff[b]`。因此问题等价于求差值数组的**最大连续子数组和**（若全为负则取 `0`）。

* **时间复杂度**：$O(n)$
* **空间复杂度**：$O(1)$

#### Python

```python
from typing import List


class Solution:

    def maxProfit(self, prices: List[int]) -> int:
        cur_gain = 0
        max_profit = 0

        for i in range(1, len(prices)):
            diff = prices[i] - prices[i - 1]
            cur_gain = max(0, cur_gain + diff)
            max_profit = max(max_profit, cur_gain)

        return max_profit

```

#### C++

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int curGain = 0;
        int maxProfit = 0;

        for (int i = 1; i < static_cast<int>(prices.size()); ++i) {
            int diff = prices[i] - prices[i - 1];
            curGain = max(0, curGain + diff);
            maxProfit = max(maxProfit, curGain);
        }

        return maxProfit;
    }
};

```

---

### 方法四：后缀最大值预处理（空间换时间）

**核心思想**：预先构建一个 `max_right` 数组，其中 `max_right[i]` 表示从下标 `i` 到末尾的最高价格（即最佳卖出价）。随后遍历每个买入日 `i`，计算 `max_right[i + 1] - prices[i]` 并取最大值。

* **时间复杂度**：$O(n)$
* **空间复杂度**：$O(n)$

#### Python

```python
from typing import List


class Solution:

    def maxProfit(self, prices: List[int]) -> int:
        n = len(prices)
        if n < 2:
            return 0

        max_right = [0] * n
        max_right[-1] = prices[-1]
        for i in range(n - 2, -1, -1):
            max_right[i] = max(max_right[i + 1], prices[i])

        res = 0
        for i in range(n - 1):
            res = max(res, max_right[i + 1] - prices[i])

        return res

```

#### C++

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int n = static_cast<int>(prices.size());
        if (n < 2) return 0;

        vector<int> maxRight(n);
        maxRight[n - 1] = prices[n - 1];
        for (int i = n - 2; i >= 0; --i) {
            maxRight[i] = max(maxRight[i + 1], prices[i]);
        }

        int res = 0;
        for (int i = 0; i < n - 1; ++i) {
            res = max(res, maxRight[i + 1] - prices[i]);
        }

        return res;
    }
};

```

---

### 方法五：暴力枚举（仅作入门对照）

**核心思想**：枚举所有可能的买入日 `i` 和更晚的卖出日 `j`（`j > i`），计算 `prices[j] - prices[i]` 的最大值。在当前约束（`n <= 100`）下能通过，但面试中通常要求优化到 $O(n)$。

* **时间复杂度**：$O(n^2)$
* **空间复杂度**：$O(1)$

#### Python

```python
from typing import List


class Solution:

    def maxProfit(self, prices: List[int]) -> int:
        res = 0
        n = len(prices)

        for i in range(n):
            for j in range(i + 1, n):
                res = max(res, prices[j] - prices[i])

        return res

```

#### C++

```cpp
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int res = 0;
        int n = static_cast<int>(prices.size());

        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                res = max(res, prices[j] - prices[i]);
            }
        }

        return res;
    }
};

```

针对 [Best Time to Buy and Sell Stock](https://neetcode.io/problems/buy-and-sell-crypto/question?list=blind75) 这道题，上面给出的五种解法本质上都在求解同一个最优化问题，但**观察角度、复杂度和适用场景**各有侧重。在窄侧边栏中，为了保证排版清晰不挤压，下面先用一张精简的核心指标对比表看清复杂度与核心思路，再逐一拆解各方法的优缺点与选型建议。

| 方法 | 时间 / 空间复杂度 | 核心视角 |
| --- | --- | --- |
| **一、一次遍历（贪心）** | $O(n)$ / $O(1)$ | 固定当前为卖出价，维护左侧最低买入价 |
| **二、双指针** | $O(n)$ / $O(1)$ | 维护买卖区间 `[l, r]`，遇更低价重设左边界 |
| **三、动态规划（Kadane）** | $O(n)$ / $O(1)$ | 转化为相邻日价差数组的最大连续子数组和 |
| **四、后缀最大值预处理** | $O(n)$ / $O(n)$ | 提前算右侧最高卖价，再逐日匹配买入价 |
| **五、暴力枚举** | $O(n^2)$ / $O(1)$ | 穷举所有合法的 `(买入日 i, 卖出日 j)` 组合 |

---

### 五种方法深度对比

* **方法一：一次遍历（贪心）—— 面试首选最优解**
* **优势**：代码最精简、逻辑最直接，时间和空间复杂度都达到理论最优，不容易写错边界。
* **局限**：需要理解“为什么维护左侧最小值就能覆盖所有最优买卖对”，对初学者而言少了一点区间直观感。
* **适用场景**：日常刷题、算法面试的首选写法（符合题目推荐的 $O(n)$ 时间与 $O(1)$ 空间要求）。


* **方法二：双指针 —— 区间语义最直观**
* **优势**：和页面编辑器里 `l`、`r` 指针推进的直觉非常贴近，当 `prices[r] <= prices[l]` 时把 `l` 跳到 `r` 的剪枝逻辑清晰易懂。
* **局限**：本质上与一次遍历等价，但多了一层指针移动的分支判断，写法略长一点。
* **适用场景**：喜欢从“左右指针维护有效窗口/交易对”角度思考的题型迁移（如滑动窗口类题目）。


* **方法三：动态规划（Kadane 思想）—— 最具泛化迁移价值**
* **优势**：把“买卖股票”抽象成“每日涨跌差值的最大子段和”，能够自然衔接到状态机 DP（如多次买卖、含冷冻期、含手续费等变体）。
* **局限**：绕了一层“价差数组”的概念，对于只做单次买卖的简单题来说显得稍微间接。
* **适用场景**：想打通“最大子数组和”与“股票系列 DP”底层联系时非常值得掌握。


* **方法四：后缀最大值预处理 —— 空间换时间、思路拆解清晰**
* **优势**：把“找未来最高卖价”和“计算当前买入利润”拆成两个独立阶段，调试和理解起来分工明确。
* **局限**：额外开辟了 $O(n)$ 的数组空间，且需要多写一轮循环，在空间受限或追求极简代码时不如前三种。
* **适用场景**：需要查询每个位置右侧最值、或作为理解单调后缀/前缀技巧的过渡写法。


* **方法五：暴力枚举 —— 仅作基准对照**
* **优势**：不需要任何技巧，直接按题意字面双重循环枚举所有 `j > i`，最不容易在思路上出错。
* **局限**：时间复杂度为 $O(n^2)$，虽然当前题目约束 `prices.length` 较小（不超过 100）可以通过，但一旦数据量放大就会超时。
* **适用场景**：刚接触算法理清题意、或作为对拍验证正确性的基准逻辑。



---

### 实战怎么选？

1. **写题与面试**：优先用 **方法一（一次遍历）** 或 **方法二（双指针）**，稳拿 $O(n)$ 时间和 $O(1)$ 空间。
2. **拓宽思维与刷变体**：顺手掌握 **方法三（Kadane 价差视角）**，后面做股票系列进阶题会顺畅很多。