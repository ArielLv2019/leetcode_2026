这是经典的 **Longest Repeating Character Replacement**（替换后的最长重复字符子串）。

核心不变量：**对任意窗口 `[left, right]`，最少需要替换的字符数是 `窗口长度 - 窗口内出现次数最多的字符频次`（即 `(right - left + 1) - max_freq`）。** 只要这个值小于或等于 `k`，窗口就是合法的。

按对话延续的 **C++** 风格，给出 **3 个最优解**（均可在 **O(n)** 时间内完成）：

---

### 1. 滑动窗口 + 历史最大频次（最推荐 / 面试首选）

**核心思路**：维护窗口内各字母频次 `freq[26]` 和**历史出现过的最大频次 `max_freq`**。当 `(right - left + 1) - max_freq > k` 时，只移动 `left` 一步（**不回退 `max_freq`**）。因为题目要的是最大长度，更小的 `max_freq` 不会产生更优答案，这样能让窗口单调扩张或平移，彻底省去内层 `while` 收缩。

```cpp
#include <algorithm>
#include <array>
#include <string>

using namespace std;

class Solution {
public:
    int characterReplacement(string s, int k) {
        array<int, 26> freq{};
        int left = 0;
        int maxFreq = 0;
        int longest = 0;

        for(int right = 0; right < static_cast<int>(s.size()); ++right){
            int idx = s[right] - 'A';
            ++freq[idx];

            //更小的maxFreq不会产生最优答案
            maxFreq = max(maxFreq, freq[idx]);

            if(right - left + 1 - maxFreq > k){
                --freq[s[left] - 'A'];
                ++left;
            }

            longest = max(longest, right - left + 1);
        }

        return longest;
    }
};


```

```python
class Solution:
    def characterReplacement(self, s: str, k: int) -> int:
        freq = [0] * 26
        left = 0
        maxFreq = 0
        longest = 0
        for right, ch in enumerate(s):
            idx = ord(ch) - ord('A')
            freq[idx] += 1

            maxFreq = max(freq[idx], maxFreq)

            if(right - left + 1 - maxFreq > k):
                freq[ord(s[left]) - ord('A')] -= 1
                left += 1

            longest = max(right - left + 1, longest)
        return longest

```

* **时间复杂度**：O(n)
* **空间复杂度**：O(1)（固定 26 个大写字母）

---

### 2. 滑动窗口 + 实时最大频次收缩（最严格 / 模板最通用）

**核心思路**：每次移动 `right` 后，用 `while ((right - left + 1) - current_max_freq > k)` 收缩 `left`，并在每次调整后重新计算窗口内 `max_freq`。虽然每步多扫 26 个字母，但**当前窗口的 `max_freq` 始终精确**，方便顺带求具体子串或改造成更复杂的约束。

```cpp
#include <algorithm>
#include <array>
#include <string>

using namespace std;

class Solution {
public:
    int characterReplacement(string s, int k) {
        array<int, 26> freq{};
        int left = 0;
        int longest = 0;
        for(int right = 0; right < static_cast<int>(s.size()); ++right){
            ++freq[s[right] - 'A'];

            while(right - left + 1 - maxFreOf(freq) > k){
                --freq[s[left] - 'A'];
                ++left;
            }

            longest = max(longest, right - left + 1);
        }

        return longest;
    }

private:
    static int maxFreOf(const array<int, 26>& freq){
        return *max_element(freq.begin(), freq.end());
    }
};


```

```python
class Solution:
    def characterReplacement(self, s: str, k: int) -> int:
        freq = [0] * 26
        left = 0
        longest = 0
        for right, ch in enumerate(s):
            freq[ord(ch) - ord("A")] += 1
            while(right - left + 1 - max(freq) > k):
                freq[ord(s[left]) - ord("A")] -= 1
                left += 1

            longest = max(longest, right - left + 1)

        return longest

```

* **时间复杂度**：O(26 * n) = O(n)
* **空间复杂度**：O(1)

---

### 3. 按目标字符枚举（26 次滑动窗口 / 思路最直觉）

**核心思路**：最终子串必定变成某个大写字母 `target`（`'A'` 到 `'Z'`）。对每个 `target` 跑一次标准滑动窗口，统计窗口内非 `target` 的数量 `replacements`；超过 `k` 就右移 `left`，合法时更新答案。

```cpp
#include <algorithm>
#include <string>

using namespace std;

class Solution {
public:
    int characterReplacement(string s, int k) {
        int longest = 0;
        int n = static_cast<int>(s.size());

        for (char target = 'A'; target <= 'Z'; ++target) {
            int left = 0;
            int replacements = 0;

            for (int right = 0; right < n; ++right) {
                if (s[right] != target) {
                    ++replacements;
                }

                while (replacements > k) {
                    if (s[left] != target) {
                        --replacements;
                    }
                    ++left;
                }

                longest = max(longest, right - left + 1);
            }
        }

        return longest;
    }
};

```

* **时间复杂度**：O(26 * n) = O(n)
* **空间复杂度**：O(1)

---

### 快速对比

| 方案 | 推荐场景 | 关键细节 |
| --- | --- | --- |
| 历史最大频次滑动窗口 | 面试首选 / 最短代码 | `max_freq` 不回退，窗口长度即答案 |
| 实时最大频次收缩 | 需要精确窗口统计时 | 每次检查前重新算 26 个字母最大值 |
| 枚举目标字符 | 讲清题意 / 易推导 | 26 轮独立窗口，最不容易想偏 |