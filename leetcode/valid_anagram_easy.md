下面给出 **Valid Anagram** 在 C++ 中两种主流思路的完整实现与复杂度分析（对应当前 [Valid Anagram](https://neetcode.io/problems/is-anagram/question) 题目中 `bool isAnagram(string s, string t)` 的签名）。

---

### 1. 思路一：字符频次统计（最优推荐）

既然只关心每种字符出现次数是否一致，且题目说明 `s` 和 `t` 都是小写英文字母，就可以用一个长度为 `26` 的数组做计数：

1. 先判断 `s.size() != t.size()`，长度不同直接返回 `false`。
2. 遍历字符串，对 `s` 中的字符计数 `+1`，对 `t` 中的字符计数 `-1`。
3. 检查计数数组是否全为 `0`；若任意位置不为 `0`，说明某字符频次不匹配，返回 `false`。

```cpp
#include <array>
#include <string>

class Solution {
public:
    bool isAnagram(std::string s, std::string t) {
        if (s.size() != t.size()) {
            return false;
        }

        std::array<int, 26> freq{};
        for (std::size_t i = 0; i < s.size(); ++i) {
            ++freq[static_cast<std::size_t>(s[i] - 'a')];
            --freq[static_cast<std::size_t>(t[i] - 'a')];
        }

        for (int count : freq) {
            if (count != 0) {
                return false;
            }
        }
        return true;
    }
};

```

* **时间复杂度**：**$O(n)$**（设 $n$ 为字符串长度；若 `s`、`t` 长度分别为 $n$、$m$ 且 $n = m$，只需一次遍历和常数次数组检查）。
* **空间复杂度**：**$O(1)$**。`freq` 固定只有 `26` 个 `int`，不随输入长度增长。

---

### 2. 思路二：排序后比较（直观备选）

如果两个字符串是字母异位词，按字典序各自排序后必然得到完全相同的字符串：

```cpp
#include <algorithm>
#include <string>

class Solution {
public:
    bool isAnagram(std::string s, std::string t) {
        if (s.size() != t.size()) {
            return false;
        }

        std::sort(s.begin(), s.end());
        std::sort(t.begin(), t.end());
        return s == t;
    }
};

```

* **时间复杂度**：**$O(n \log n)$**（排序占主导，设 $n = \text{s.size()}$）。
* **空间复杂度**：**$O(1)$** 到 **$O(\log n)$**（取决于标准库排序的栈空间开销；若按值传参复制了 `s` 和 `t`，则为 **$O(n)$**）。

---

### 两种思路对比

| 维度 | 频次统计（`array<int, 26>`） | 排序比较（`std::sort`） |
| --- | --- | --- |
| **时间复杂度** | **$O(n)$**（更快） | **$O(n \log n)$** |
| **空间复杂度** | **$O(1)$** | **$O(1)$**～**$O(\log n)$** |
| **字符集假设** | 依赖固定范围（如 `'a'-'z'`） | 适用于任意可比较字符类型 |
| **原串修改** | 不修改传入副本 | 原地排序传入副本 |


下面给出 **Valid Anagram** 在 Python 中的几种常见解法（对应 NeetCode 题目签名 `def isAnagram(self, s: str, t: str) -> bool:`）。

---

### 1. 频次计数法（推荐，清晰且适合面试）

利用 `collections.Counter` 统计两个字符串中每个字符的出现次数，直接比较频次字典是否相等：

```python
from collections import Counter


class Solution:
    def isAnagram(self, s: str, t: str) -> bool:
        if len(s) != len(t):
            return False
        return Counter(s) == Counter(t)

```

* **时间复杂度**：**$O(n)$**（设 $n$ 为字符串长度；若 `s`、`t` 长度不等直接返回 `False`）。
* **空间复杂度**：**$O(1)$**（小写英文字母最多 26 个键，字典大小有常数上界；若扩展到任意字符集，则为字符集大小 $O(k)$）。

---

### 2. 一行精简写法（同样基于 `Counter`）

在 Python 中，`Counter(s) == Counter(t)` 本身就会在字符种类或频次不同时返回 `False`，写起来更紧凑：

```python
from collections import Counter


class Solution:
    def isAnagram(self, s: str, t: str) -> bool:
        return Counter(s) == Counter(t)

```

---

### 3. 排序比较法（直观备选）

两个字符串若互为字母异位词，各自排序后得到的字符序列必然完全相同：

```python
class Solution:
    def isAnagram(self, s: str, t: str) -> bool:
        if len(s) != len(t):
            return False
        return sorted(s) == sorted(t)

```

* **时间复杂度**：**$O(n \log n)$**（排序占主导）。
* **空间复杂度**：**$O(n)$**（`sorted()` 会生成新的排序后列表）。

---

### 4. 纯数组计数法（贴近前面 C++ 的 26 桶思路）

如果面试官想看不用 `Counter`、手动维护计数的写法，在 Python 中也可以用长度为 `26` 的列表：

```python
class Solution:
    def isAnagram(self, s: str, t: str) -> bool:
        if len(s) != len(t):
            return False

        freq = [0] * 26
        base = ord('a')
        for ch_s, ch_t in zip(s, t):
            freq[ord(ch_s) - base] += 1
            freq[ord(ch_t) - base] -= 1

        return all(count == 0 for count in freq)

```

* **时间复杂度**：**$O(n)$**
* **空间复杂度**：**$O(1)$**（固定 26 个元素）

---

### 总结建议

* **日常刷题 / 面试**：首选 `Counter(s) == Counter(t)`，简洁不易出错，且天然支持 Unicode 字符（如中文、带重音字母等）。
* **想展示底层计数逻辑**：用 `freq = [0] * 26` + `ord()`，思路和前面 C++ 的 `std::array<int, 26>` 完全一致。