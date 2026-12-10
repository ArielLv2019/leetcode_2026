以下是为你整合浓缩的 **资深 Python / C++ 工程师 LeetCode 终极备战与执行清单**。你可以将其作为每日刷题与考前复盘的总纲，按阶段逐项打钩推进。

---

### 一、 总体备战策略与双语言分工

* **战略目标**：重质不重量（精刷 **150–200 题**），重点展示资深工程师的**需求澄清、Trade-off 权衡、内存/并发安全及边缘防御**能力。
* **双语言分工**：
* **Python（算法白板首选）**：用于常规数组、字符串、树、图、DP 题目；利用 `collections`、`heapq`、`bisect`、`lru_cache` 10 分钟快速出码，留出充分时间与面试官探讨扩展性。
* **C++17/20（系统与并发必杀技）**：用于系统组件设计（Design）、多线程并发（Concurrency）、自定义数据结构及底层性能敏感岗位；重点展示 RAII、零拷贝视图（`std::string_view` / `std::span`）与现代同步原语。



---

### 二、 分阶段核心刷题清单

#### 阶段 1：基础模式热身（第 1–2 周，约 75 题）

* **题单范围**：**Blind 75** 或 **NeetCode 150**（主攻 Medium 难度）。
* **5 大核心算法模板与高频代表真题（15 题必刷）**：
* **滑动窗口**：`3`（无重复最长子串）、`76`（最小覆盖子串 — 收缩时机反转）、`424`（替换后的最长重复字符）
* **单调栈**：`739`（每日温度）、`84`（柱状图最大矩形 — 首尾哨兵法）、`42`（接雨水 — 横向凹槽分层）
* **并查集（Union-Find）**：`684`（冗余连接）、`721`（账户合并 — 实体哈希映射）、`399`（除法求值 — 带权并查集）
* **Dijkstra 最短路**：`743`（网络延迟时间）、`1631`（最小体力消耗路径 — 瓶颈边权）、`787`（K 站中转最便宜航班 — 分层状态维度）
* **答案空间二分**：`875`（爱吃香蕉的珂珂）、`410`（分割数组的最大值 — Min-Max 经典）、`778`（水位上升的泳池中游泳）



#### 阶段 2：系统组件设计（Design）核心题单（第 3 周，20 题 — **资深岗极高频**）

* **缓存与键值存储（必考）**：
* `146` LRU Cache（掌握 `std::list::splice` 零分配移动 + 手写双向链表 Rule of Five + 分片锁扩展思路）
* `460` LFU Cache（双哈希表维护 `min_freq`）
* `981` Time Based Key-Value Store（MVCC 快照二分思想）
* `1146` Snapshot Array（写时复制 Copy-on-Write）
* `706` Design HashMap、`432` All O`one Data Structure


* **分布式流控与调度模型**：
* `362` Design Hit Counter（固定 300 长度环形缓冲区 Circular Buffer）
* `359` Logger Rate Limiter（TTL 过期清理防 OOM）
* `355` Design Twitter（拉模式多路归并 vs 推模式权衡）
* `642` Design Search Autocomplete System（Trie + Top-K）
* `1472` Design Browser History（动态数组 + 游标指针）


* **文件系统、序列化与迭代器**：
* `588` Design In-Memory File System（类 VFS 统一节点抽象）
* `297` Serialize and Deserialize Binary Tree
* `380` / `381` Insert Delete GetRandom O(1)（数组末尾交换 `pop_back` 技巧）
* `341` Flatten Nested List Iterator（显式栈惰性求值 Lazy Evaluation）
* `284` Peeking Iterator、`208` Implement Trie、`155` Min Stack、`716` Max Stack



#### 阶段 3：C++ 多线程并发（Concurrency）核心题单（第 3 周，8 题）

* `1188` **Design Bounded Blocking Queue**（**必考第一题**：`mutex` + 双 `condition_variable` + 谓词防虚假唤醒 + 锁外 `notify` + `close()` 优雅关闭）
* `1242` **Web Crawler Multithreaded**（线程池 + `active_workers` 计数防主线程提前退出）
* `1226` **The Dining Philosophers**（资源分级破除循环等待 / C++17 `std::scoped_lock`）
* `1115` Print FooBar Alternately、`1116` Print Zero Even Odd、`1117` Building H2O、`1195` Fizz Buzz Multithreaded、`1279` Traffic Light Controlled Intersection

#### 阶段 4：目标公司真题冲刺（第 4 周起，约 50 题）

* 使用 LeetCode Premium 按目标公司（近 3–6 个月高频 Tag）筛选 Top 50 过两遍。

---

### 三、 现代 C++（C++17/20）刷题语法与防坑速查

* **高频提效特性**：
* **结构化绑定与就地构造**：`for (const auto& [k, v] : map)`、`map.try_emplace(k, args...)`、`set.contains(x)`（C++20）。
* **零拷贝视图**：只读字符串切片用 `std::string_view`，数组切片用 `std::span<const int>`（C++20）。
* **零开销递归 Lambda**：`auto dfs = [&](auto&& self, int u) -> void { ... self(self, v); };`（替代有堆分配和虚调用开销的 `std::function`）。
* **自定义堆比较器（注意与 `sort` 相反）**：小顶堆写 `a > b`（`auto cmp = [](const auto& a, const auto& b) { return a.first > b.first; };`）。


* **必须规避的 6 大陷阱**：
1. **严禁无符号减法下溢**：用 `std::ssize(nums)` 或 `static_cast<int>(nums.size())` 替代 `nums.size() - 1`。
2. **防二分中点溢出**：使用 `std::midpoint(left, right)`（C++20）或 `left + (right - left) / 2`。
3. **比较器严格弱序**：`std::sort` 比较器相等时**必须返回 `false**`（绝不写 `<=` 或 `>=`）。
4. **关联容器查找**：`std::set` / `std::map` 必须调用成员函数 `s.lower_bound(x)`，禁止调全局 `std::lower_bound`（会退化为 $O(N)$）。
5. **`multiset` 删单个元素**：必须传迭代器 `ms.erase(ms.find(x))`，传值会删光所有重复项。
6. **并发条件等待**：永远用 `cv.wait(lock, predicate)` 或 `while (!cond)` 防御虚假唤醒，禁止写 `if (!cond)`。



---

### 四、 资深工程师“模拟面试”执行规范（45 分钟标准流程）

1. **前 3–5 分钟（澄清与对齐）**：主动确认输入规模、异常/空输入、并发线程安全要求及返回值约定。
2. **编码前（方案与 Trade-off）**：先讲清思路与时间/空间复杂度，对比至少两种方案的优劣（如内存受限 vs 延迟敏感），征得面试官认可后再动笔。
3. **编码中（模块化与可读性）**：语义化命名，抽离 Helper 函数，合理预分配 `reserve()`，边写边简述核心逻辑。
4. **编码后（主动 Dry Run 验证）**：主动代入**空输入、单元素、重复元素、极大/极小值**走读代码并修正边界，同时准备 1–2 分钟的 **Follow-up 扩展讨论**（如单机缓存如何扩展为分布式/分片高并发架构）。





## 阶段 1 提到的 **Blind 75** 和 **NeetCode 150** 都有非常成熟的总入口网站，同时 LeetCode 官方也有对应的精选题单。

### 1. 推荐总入口（按专题分类 + 进度追踪）

* **NeetCode 路线图总入口（最推荐）**：[https://neetcode.io/roadmap](https://neetcode.io/roadmap)
* **特点**：以可视化拓扑图展示所有核心专题，支持一键切换 **Blind 75** 或 **NeetCode 150** 题单，内置进度勾选、Python / C++ 标准代码参考以及免费视频讲解。


* **NeetCode 列表视图（适合按专题快速跳转）**：[https://neetcode.io/practice](https://neetcode.io/practice)
* **特点**：直接按数组、双指针、滑动窗口、栈、二分、链表、树、图、DP 等专题折叠分类，每道题点击即可直接跳转到 LeetCode 英文原题页面。


* **LeetCode 官方精选题单（Top Interview 150）**：[https://leetcode.com/studyplan/top-interview-150/](https://leetcode.com/studyplan/top-interview-150/)
* **特点**：LeetCode 官方整理的 150 道面试经典题，支持直接在站内记录学习计划与提交历史（部分标注锁头图标的题目需要 LeetCode Premium 会员）。



---

### 2. 前面提到的 15 道五大核心模式代表真题直达链接

如果想直接从那 15 道核心模板题开始热身，可以直接点击下方对应链接：

* **滑动窗口（Sliding Window）**
* [LC 3. Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/)
* [LC 76. Minimum Window Substring](https://leetcode.com/problems/minimum-window-substring/)
* [LC 424. Longest Repeating Character Replacement](https://leetcode.com/problems/longest-repeating-character-replacement/)


* **单调栈（Monotonic Stack）**
* [LC 739. Daily Temperatures](https://leetcode.com/problems/daily-temperatures/)
* [LC 84. Largest Rectangle in Histogram](https://leetcode.com/problems/largest-rectangle-in-histogram/)
* [LC 42. Trapping Rain Water](https://leetcode.com/problems/trapping-rain-water/)


* **并查集（Union-Find）**
* [LC 684. Redundant Connection](https://leetcode.com/problems/redundant-connection/)
* [LC 721. Accounts Merge](https://leetcode.com/problems/accounts-merge/)
* [LC 399. Evaluate Division](https://leetcode.com/problems/evaluate-division/)


* **Dijkstra 最短路**
* [LC 743. Network Delay Time](https://leetcode.com/problems/network-delay-time/)
* [LC 1631. Path With Minimum Effort](https://leetcode.com/problems/path-with-minimum-effort/)
* [LC 787. Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/)


* **答案空间二分（Binary Search on Answer）**
* [LC 875. Koko Eating Bananas](https://leetcode.com/problems/koko-eating-bananas/)
* [LC 410. Split Array Largest Sum](https://leetcode.com/problems/split-array-largest-sum/)
* [LC 778. Swim in Rising Water](https://leetcode.com/problems/swim-in-rising-water/)