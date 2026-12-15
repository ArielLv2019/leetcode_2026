这道 **Valid Palindrome**（有效回文串，可在 [NeetCode](https://neetcode.io/problems/is-palindrome/question?list=blind75) 练习）用**相向双指针**可以在 **O(n)** 时间和 **O(1)** 额外空间内完成判断。

### 核心思路

1. **初始化指针**：左指针 `left = 0`，右指针 `right = s.size() - 1`。
2. **跳过无效字符**：移动 `left` 或 `right`，跳过不是字母或数字（`isalnum`）的字符。注意循环条件里必须保持 `left < right`，防止越界。
3. **忽略大小写比较**：将两侧有效字符统一转为小写（`tolower`）后比较：
* 若不相等，直接返回 `false`。
* 若相等，`left++`、`right--`，继续向中间逼近。


4. **结束条件**：当 `left >= right` 时说明所有对应位置都匹配，返回 `true`。

---

### C++ 参考代码

```cpp
#include <cctype>
#include <string>

class Solution {
public:
    bool isPalindrome(string s) {
        int left = 0;
        int right = static_cast<int>(s.size() -1);

        while(left < right){
            while(left < right && !isalnum(static_cast<unsigned char>(s[left]))) {
                ++left;
            }
            while(left < right && !isalnum(static_cast<unsigned char>(s[right]))) {
                --right;
            }
            if(left < right){ // 这个判断可以删除
                if(tolower(static_cast<unsigned char>(s[left])) != 
                   tolower(static_cast<unsigned char>(s[right]))) {
                        return false;
                } 
            }
            ++left;
            --right;
        }
        
        return true;
    }
};


```

---

### 细节与复杂度

* **为什么要先转成 `unsigned char` 再传给 `isalnum` / `tolower`？** 在部分平台上 `char` 默认有符号，若输入扩展 ASCII 字符（大于 127 的字节），直接传负数给 `<cctype>` 函数会导致未定义行为。
* **时间复杂度**：O(n)，两个指针各自最多遍历字符串一次。
* **空间复杂度**：O(1)，只用了常数级额外变量，没有创建过滤或反转后的新字符串。


## 把这道 Valid Palindrome 双指针解法改写成 Python 代码并说明关键差异
### Python 参考代码

```python
class Solution:
    def isPalindrome(self, s: str) -> bool:
        left, right = 0, len(s)-1

        while left < right:
            while left < right and not s[left].isalnum():
                left += 1

            while left < right and not s[right].isalnum():
                right -= 1

            if s[left].lower() != s[right].lower():
                return False

            left += 1
            right -= 1

        return True

```

---

### C++ 与 Python 的关键差异

* **字符类型与 `unsigned char` 转换**：C++ 里 `s[left]` 是 `char`（可能带符号），直接传给 `<cctype>` 中的 `isalnum` / `tolower` 在扩展 ASCII 下可能触发未定义行为，因此需要转为 `unsigned char`；Python 的 `str` 是 Unicode 字符序列，直接调用方法 `s[left].isalnum()` 和 `s[left].lower()` 即可，无需手动转换字节符号。
* **内层循环后的 `if (left < right)` 判断**：Python 的 `while left < right` 循环体在每次迭代时都会重新检查外层条件，因此跳出两个内层 `while` 后必定满足 `left < right`，不需要再写一次 `if (left < right)`。
* **语言与性能特性**：Python 字符串不可变，但双指针原地索引不会新建子串，空间复杂度同样是 **O(1)**，时间复杂度为 **O(n)**；不过在高频循环中，Python 的方法调用（`.isalnum()`、`.lower()`）通常比 C++ 内联/库函数有更高的解释器开销。