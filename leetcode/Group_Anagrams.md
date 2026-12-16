你当前页面切换到的是 [Group Anagrams](https://neetcode.io/problems/anagram-groups/question?list=blind75)（字母异位词分组），目标是把字符串数组 `strs` 中所有互为字母异位词的字符串分到同一子列表中（返回顺序不限）。

结合题目推荐的复杂度（$O(m \cdot n)$ 时间、$O(m)$ 空间，其中 $m$ 为字符串数量，$n$ 为最长字符串长度），下面给出**最优的三种解法**及 **Python** 和 **C++** 实现。

---

### 解法一：26 字母频次数组作哈希键（理论最优解）

**核心思想**：互为字母异位词的字符串，各字符（`'a'` 到 `'z'`）出现的频次完全相同。为每个字符串统计长度为 `26` 的频次数组 `count`，将其作为哈希表的 Key 来分组。

* **时间复杂度**：$O(m \cdot n)$，每个字符串只需扫描一次统计 26 个字母频次。
* **空间复杂度**：$O(m \cdot n)$（包含存储结果与键的空间；若仅计辅助哈希表结构为 $O(m)$）。

#### Python

```python
class Solution:
    def groupAnagrams(self, strs: list[str]) -> list[list[str]]:
        groups = {}

        for s in strs:
            count = [0] * 26
            for c in s:
                count[ord(c) - ord('a')] += 1
            groups.setdefault(tuple(count), []).append(s)
            
        return list(groups.values())

```

#### C++

```cpp
#include <array>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        struct Vector26Hash {
            size_t operator()(const vector<int>& cnt) const noexcept {
                size_t h = 0;
                for(int x : cnt) {
                    h = h * 131 + static_cast<int>(x);
                }
                return h;
            }
        };

        unordered_map<vector<int>, vector<string>, Vector26Hash> groups;
        for(const string& str : strs){
            vector<int> cnt(26, 0);
            for(const char& ch : str){
                ++cnt[ch - 'a'];
            }
            groups[cnt].push_back(str);
        }

        vector<vector<string>> res;
        for(auto& [_, val] : groups){
            res.push_back(move(val));
        } 
        return res;
    }
};

```

---

### 解法二：编码后的频次特征串作哈希键（免自定义哈希）

**核心思想**：同样基于 26 字母频次，但把频次编码成固定格式的字符串（如 `"#1#0#2..."`），直接利用语言内置的字符串哈希作为 `unordered_map` 或 `dict` 的 Key，避免在 C++ 中手写数组哈希仿函数。

* **时间复杂度**：$O(m \cdot n)$
* **空间复杂度**：$O(m \cdot n)$

#### Python

```python
class Solution:
    def groupAnagrams(self, strs: list[str]) -> list[list[str]]:
        groups = {}
        for s in strs:
            count = [0] * 26
            for ch in s:
                count[ord(ch) - ord("a")] += 1

            keys = "#" + "#".join(str(x) for x in count)
            # keys: #1#0#1#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#0#2#0#0#0#0#0#0
            groups.setdefault(keys, []).append(s)

        return list(groups.values())

```

#### C++

```cpp
#include <string>
#include <vector>
#include <unordered_map>
#include <utility>

using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string> & strs){
        auto makeKey = [](const string& str) -> string {
            vector<int> cnt(26,0);
            for(char c : str){
                ++cnt[c-'a'];
            }

            string key;
            for(int x : cnt){
                key += "#" + to_string(x);
            }
            return key;
        };

        unordered_map<string, vector<string>> groups;
        groups.reserve(strs.size());
        for(const auto& str : strs){
            groups[makeKey(str)].push_back(str);
        }

        vector<vector<string>> res;
        for (const auto& [_, val] : groups){
            res.push_back(move(val));
        }
        return res;
    }
};

```

---

### 解法三：排序字符串作哈希键（代码最简洁、工程实用）

**核心思想**：互为字母异位词的字符串按字典序排序后会得到完全相同的规范化字符串（例如 `"eat"`、`"tea"`、`"ate"` 排序后都是 `"aet"`）。以此作为哈希表 Key 归类最直观。

* **时间复杂度**：$O(m \cdot n \log n)$，需要对每个长度至多为 $n$ 的字符串排序。
* **空间复杂度**：$O(m \cdot n)$

#### Python

```python
from collections import defaultdict
from typing import List


class Solution:

    def groupAnagrams(self, strs: List[str]) -> List[List[str]]:
        groups = defaultdict(list)

        for s in strs:
            key = "".join(sorted(s))
            groups[key].append(s)

        return list(groups.values())

```

#### C++

```cpp
#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;
        groups.reserve(strs.size());

        for (const string& s : strs) {
            string key = s;
            sort(key.begin(), key.end());
            groups[key].push_back(s);
        }

        vector<vector<string>> res;
        res.reserve(groups.size());
        for (auto& [_, bucket] : groups) {
            res.push_back(move(bucket));
        }
        return res;
    }
};

```

针对 [Group Anagrams](https://neetcode.io/problems/anagram-groups/question?list=blind75) 的这三种解法，它们的核心思路都是“为每个字符串构造规范化键（Key），用哈希表把相同 Key 的字符串聚到一起”，差异主要集中在**构造 Key 的方式**、**时间复杂度系数**以及**语言实现成本**上。为了适配窄侧边栏，下面先用一张精简表看清核心维度，再拆解细节差异与选型建议。

| 解法 | 时间复杂度 | 建键方式与语言成本 |
| --- | --- | --- |
| **一、26 字母频次数组建键** | $O(m \cdot n)$ | 统计 `'a'..'z'` 频次；Python 用 `tuple`，C++ 需自定义 `array<int, 26>` 哈希 |
| **二、频次编码特征串建键** | $O(m \cdot n)$ | 频次拼接成带分隔符字符串（如 `#1#0...`）；两语言可直接复用内置字符串哈希 |
| **三、排序字符串建键** | $O(m \cdot n \log n)$ | 组内字符排序得规范串；代码最短、可读性高，但多一层排序开销 |

---

### 三种解法深度对比

* **解法一：26 字母频次数组建键 —— 渐近复杂度最优**
* **优势**：完全避开排序，对每个长度为 $n$ 的字符串只做线性扫描，整体时间复杂度为 $O(m \cdot n)$，贴合题目推荐的线性级别目标（约束中 $m \le 10000, n \le 100$）。
* **代价与细节**：Python 中列表不能直接做字典键，需要转成 `tuple`（产生一次元组拷贝）；C++ 的 `std::unordered_map` 默认不支持 `std::array<int, 26>`，需要额外写哈希仿函数，否则容易出现哈希碰撞偏多或写起来较啰嗦。


* **解法二：频次编码特征串建键 —— 免自定义哈希的折中方案**
* **优势**：保留了 $O(m \cdot n)$ 的频次统计优势，同时把键变成标准字符串，在 Python 和 C++ 中都能直接交给内置字符串哈希处理，省去了手写数组哈希的麻烦。
* **代价与细节**：每个字符串都要额外拼接出一段特征串（如带 `#` 分隔符，防止频次位数歧义，比如 `1` 和 `11` 连在一起被误读为 `111`），会产生一定的字符串分配与拼接常数开销。


* **解法三：排序字符串建键 —— 代码最简洁、工程上手最快**
* **优势**：逻辑最直观，Python 一行 `"".join(sorted(s))`、C++ 用 `std::sort` 即可完成规范化，几乎不会写错，面试白板或快速写题时出错率最低。
* **代价与细节**：时间复杂度多出 $\log n$ 因子（$O(m \cdot n \log n)$）；当字符串很长时不如前两种快，但在当前 $n \le 100$ 的规模下实际运行差距往往很小。



---

### 选型建议

1. **追求理论最优或被追问“不用排序怎么优化”**：选 **解法一**（Python 可直接写，C++ 面试时可说明自定义哈希或直接切到解法二）。
2. **想要 $O(m \cdot n)$ 思路但不想在 C++ 里折腾自定义数组哈希**：选 **解法二**，记得保留分隔符（如 `#`）避免数字拼接歧义。
3. **快速写题、追求极简代码与高可读性**：选 **解法三**，先写出清晰版本，再补充频次统计优化思路。