## sorted(s) 返回的是 list，而 list 是不可哈希的,在 Python 中，如果给内置函数 `sorted()` 传入一个 `str`（字符串）类型的参数，它会把字符串当作可迭代的字符序列按 Unicode 码点（字母表/ASCII 顺序）排序，**返回一个由单个字符组成的 `list`（列表）**——**不是 `str**`。


### 1. `sorted(s)` 的实际返回示例

```python
sorted("actt")  # 返回 ['a', 'c', 't', 't']（类型是 list，不是 'actt'）
sorted("")      # 返回 []（空列表）

```

### 2. 怎么把它转成可作 `dict` 键的字符串或元组？

* **拼回字符串（最常用）**：用 `"".join(sorted(s))` 把字符列表拼成一个新字符串：
```python
"".join(sorted("actt"))  # 返回 "actt"（类型是 str，可作 dict key）

```
* **或者转成 `tuple**`：`tuple(sorted(s))` 会返回 `('a', 'c', 't', 't')`（类型是 tuple，同样可作 dict key）。
