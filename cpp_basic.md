## 在 C++ 中，`std::unordered_set` 判断某个元素是否存在，最常用的成员函数是 **`count()`** 和 **`find()`**（C++20 起还新增了 **`contains()`**）。

### 1. `count(key)`（最常用、最直观）

因为 `unordered_set` 中的元素互不相同，某个元素出现的次数只能是 `0` 或 `1`：

```cpp
if (seen.count(complement) > 0) { // 也可以简写成 if (seen.count(complement))
    // 存在
}

```

* **优点**：语义直接，写成 `if (seen.count(x))` 非常简洁。
* **注意**：返回类型是 `size_t`（无符号整数），存在返回 `1`，不存在返回 `0`。

---

### 2. `find(key)`（经典写法，兼容所有现代 C++ 标准）

查找指定元素，返回指向该元素的迭代器；如果不存在，则返回 `seen.end()`：

```cpp
if (seen.find(complement) != seen.end()) {
    // 存在
}

```

* **优点**：所有 C++ 标准（C++11 起）都支持，也是 C++ 关联容器/无序容器最经典的查找方式；如果后续还需要用这个迭代器做其他操作，可以直接复用。

---

### 3. `contains(key)`（C++20 及以上支持，最清晰）

如果编译器开启了 **C++20** 或更高标准，可以直接用 `contains()`，返回 `bool`：

```cpp
if (seen.contains(complement)) {
    // 存在
}

```

* **优点**：返回值就是 `bool`（`true` / `false`），可读性最好，也不存在把 `size_t` 隐式转成 `bool` 的视觉负担。
* **注意**：在 C++17 及更早标准下不可用，刷题或老标准环境下用 `count()` 或 `find()` 更稳妥。

---

### 总结建议

* **刷题 / 通用写法**：用 **`seen.count(complement)`** 或 **`seen.find(complement) != seen.end()`** 最保险。
* **C++20 新标准环境**：优先用 **`seen.contains(complement)`**。