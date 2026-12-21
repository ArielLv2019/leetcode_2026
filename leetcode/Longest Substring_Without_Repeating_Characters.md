针对 **Longest Substring Without Repeating Characters**（无重复字符的最长子串），题目要求在给定字符串 `s` 中找到不含重复字符的最长子串长度。按对话延续的 **C++** 风格，下面给出 **3 个最优解**（按工程与面试推荐度排序）：

---

### 1. 滑动窗口 + 固定数组索引跳转（最推荐 / 面试首选）

**核心思路**：用双指针 `[left, right]` 维护无重复字符窗口，并用 `last_idx[256]` 记录每个字符上次出现的下标（初始化为 `-1`）。当遇到重复字符且其上次位置 `>= left` 时，直接把 `left` 跳到 `last_idx[c] + 1`，无需逐格收缩。

```cpp
#include <algorithm>
#include <string>
#include <array>

using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        if (s.empty()){
            return 0;
        }

        int longest = 0;
        int left = 0;

        // 记录每个字符上次出现的下标（初始化为-1)
        array<int, 256> lastIdx;
        lastIdx.fill(-1);

        for(int right = 0; right < static_cast<int>(s.size()); ++right){
            unsigned char c = static_cast<unsigned char>(s[right]);

            // 当遇到重复字符且上次位置>=left,把left跳到lastIdx[c] + 1,无需逐个收缩
            // 当 lastIdx[c] == left 时，说明 s[left] 和 s[right] 是同一个字符，窗口里已经出现重复了，必须把 left 推进到 left + 1
            // >= left 表示“上次出现的位置还在当前窗口 [left, right] 内”，必须跳过。
            if (lastIdx[c] >= left){
                left = lastIdx[c] + 1;
            }
            lastIdx[c] = right;
            longest = max(longest, right - left + 1);

        }
        return longest;
    }
};

```

```python
class Solution:
    def lengthOfLongestSubstring(self, s: str) -> int:
        if len(s) == 0:
            return 0

        lastIdx = {}
        left, longest = 0, 0
        for right, ch in enumerate(s):
            if ch in lastIdx and lastIdx[ch] >= left:
                left = lastIdx[ch] + 1
            
            lastIdx[ch] = right
            longest = max(longest, right - left + 1)


        return longest
```

* **时间复杂度**：O(n)（单次遍历，常数极小）
* **空间复杂度**：O(1)（固定 256 大小的 ASCII 表；若字符集扩展到 Unicode 可改用 `unordered_map<char32_t, int>`）
* **优点**：没有哈希开销、无分支回退，适合大字符串与高吞吐场景。

---

### 2. 滑动窗口 + 哈希集合 / 布尔数组逐格收缩（最直观 / 易改写）

**核心思路**：维护窗口内字符集合 `in_window`。当 `s[right]` 已在窗口内时，循环右移 `left` 并移除 `s[left]`，直到窗口重新合法。

```cpp
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        if (s.empty()){
            return 0;
        }

        int longest = 0;
        int left = 0;
        // 记录每个字符上次出现的下标（初始化为-1)
        vector<bool> inWindow(256, false);
        for(int right = 0; right < static_cast<int>(s.size()); ++right){
            unsigned char c = static_cast<unsigned char>(s[right]);
            while(inWindow[c]){
                inWindow[static_cast<unsigned char>(s[left])] = false;
                ++left;
            }

            inWindow[c] = true;
            longest = max(longest, right - left + 1);

        }
        return longest;
    }
};

```

* **时间复杂度**：O(n)（`left` 和 `right` 各最多移动 n 次）
* **空间复杂度**：O(1)（固定字符集）
* **优点**：最符合“滑动窗口模板”的直觉，改造成“至多包含 K 个不同字符”**或**“子串约束”时最不容易出错。

---

### 3. 滑动窗口 + 频次计数（通用约束扩展 / 工程备选）

**核心思路**：用 `count[256]` 统计当前窗口内各字符频次，当 `count[c] > 1` 时收缩 `left` 直到频次归 1。逻辑与解法 2 同构，但把“是否存在”升级为“计数”。

```cpp
#include <algorithm>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        vector<int> freq(256, 0);
        int left = 0;
        int longest = 0;

        for (int right = 0; right < static_cast<int>(s.size()); ++right) {
            unsigned char c = static_cast<unsigned char>(s[right]);
            ++freq[c];

            while (freq[c] > 1) {
                --freq[static_cast<unsigned char>(s[left])];
                ++left;
            }

            longest = max(longest, right - left + 1);
        }

        return longest;
    }
};

```

* **时间复杂度**：O(n)
* **空间复杂度**：O(1)
* **优点**：天然适配变体题（如求最长子串起止下标、或后续扩展到频次上限约束）。

---

### 快速对比

| 方案 | 推荐场景 | 关键细节 |
| --- | --- | --- |
| 数组索引跳转 | 追求极致性能 / 面试最优 | 必须判断 `last_idx[c] >= left`，防止跳回窗口左侧 |
| 布尔数组逐格收缩 | 模板刷题 / 讲清窗口不变式 | `left` 单调不减，注意用 `unsigned char` 索引防负值 |
| 频次计数滑动窗口 | 后续扩展频次/区间变体 | 收缩时先减 `freq[s[left]]` 再 `++left` |