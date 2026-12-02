# C++ 数据结构手写练习

这里收录了 C++ 面试和 Hot 100 常见的 21 种数据结构。源码使用 `jgl::ds` 命名空间，每种结构对应一个头文件。算法和存储由本目录的代码实现，元素构造、内存分配、所有权和比较借助 C++ 标准库的基础设施。

基础容器沿用了 `JRenderLab/include/jrl/core` 的手写实现，并调整了循环队列的底层存储、扩容和部分边界处理。AVL 树、红黑树、树状数组和线段树在这里实现。Hot 100 用到的字节字符串由这里的 `Vector<char>` 实现。所有头文件都可以独立于 `JRenderLab` 和图形作业使用。

## 在 Visual Studio 中阅读

用 Visual Studio 打开 `JGraphicsLab` 文件夹，在解决方案资源管理器中展开 `data_structures`，打开感兴趣的头文件。从仓库根目录引用时，可以选一个结构，或通过 [Core.h](Core.h) 一次包含全部结构。

```cpp
#include "data_structures/HashMap.h"
#include "data_structures/SegmentTree.h"

jgl::ds::HashMap<int, int> inventory;
inventory[42] = 3;

jgl::ds::SegmentTree<int> scores{3, 1, 4, 2};
scores.set(1, 5);
const int total = scores.rangeSum(0, 3); // 3 + 5 + 4 = 12
```

这些语句可放在 `main()` 或已有函数内。编译时用 C++20，并把仓库根目录加入头文件搜索路径。

### 运行 .cpp 示例

[DataStructuresDemo.cpp](DataStructuresDemo.cpp) 演示 21 种结构的调用。Visual Studio 打开仓库文件夹后，在启动项选 `data_structures_demo.exe`，按 Ctrl+F5 运行。可以在 `demoLinearContainers`、`demoHashAndHeap`、`demoTrees` 或 `demoGraphAndRanges` 中打断点，再单步进入容器实现。模板定义放在头文件中，编译器在使用具体类型时生成代码。

配套的 100 道题和参考解见 [Hot 100 倒序索引](../leetcode/hot100/README.md)。

## 实现目录

| 结构 | 实现要点 | 主要操作复杂度 |
| --- | --- | --- |
| [固定数组 Array](Array.h) | 对象内部的连续存储，容量写入类型 | 下标访问 O(1)，遍历 O(n) |
| [动态数组 Vector](Vector.h) | 分开管理内存与对象生命周期，按倍数扩容 | 下标 O(1)，尾插均摊 O(1)，中间插删 O(n) |
| [字节字符串 String](String.h) | 用动态数组保存字节，显式实现拼接、切片和前缀匹配 | 下标 O(1)，尾添均摊 O(1)，切片 O(片段长度) |
| [单链表 SinglyLinkedList](SinglyLinkedList.h) | 头尾指针、前驱关系、原地反转 | 头插删和尾插 O(1)，查找与反转 O(n) |
| [双链表 DoublyLinkedList](DoublyLinkedList.h) | 节点前后链接，按迭代器摘链 | 两端插删和按位置删除 O(1)，按值查找 O(n) |
| [栈 Stack](Stack.h) | 用动态数组的尾部实现 LIFO | 进栈均摊 O(1)，出栈和读栈顶 O(1) |
| [队列 Queue](Queue.h) | 复用环形存储，从尾入队、从头出队 | 入队均摊 O(1)，出队与读队头 O(1) |
| [双端队列 Deque](Deque.h) | 环形索引、空槽对象的构造和销毁 | 两端插入均摊 O(1)，两端删除与下标访问 O(1) |
| [哈希映射 HashMap](HashMap.h) | 拉链法处理冲突，按装载因子扩桶 | 查找、插入、删除平均 O(1)，冲突最坏 O(n) |
| [哈希集合 HashSet](HashSet.h) | 复用哈希映射，记录键是否存在 | 与哈希映射相同 |
| [二叉堆 BinaryHeap](BinaryHeap.h) | 数组表示完全二叉树，上浮、下沉、批量建堆 | 堆顶 O(1)，插入均摊 O(log n)，删除 O(log n)，建堆 O(n) |
| [优先队列 PriorityQueue](PriorityQueue.h) | 复用二叉堆，按比较器决定出队顺序 | 与二叉堆相同 |
| [二叉树 BinaryTree](BinaryTree.h) | 子树所有权，前序、中序、后序和层序遍历 | 遍历 O(n)，子树替换耗时与被替换的节点数成正比 |
| [二叉搜索树 BinarySearchTree](BinarySearchTree.h) | 有序查找，删除双子节点时摘下后继 | 查找、插入、删除 O(h)，最坏 h = n |
| [AVL 树 AvlTree](AvlTree.h) | 保存高度，四种旋转恢复平衡 | 查找、插入、删除最坏 O(log n) |
| [红黑树 RedBlackTree](RedBlackTree.h) | 黑色哨兵、变色与旋转，插入和删除修复 | 查找、插入、删除最坏 O(log n) |
| [字典树 Trie](Trie.h) | 共享字节前缀，区分路径和完整词 | 插入、完整词和前缀查询平均 O(L) |
| [并查集 DisjointSet](DisjointSet.h) | 父指针树，路径压缩和按秩合并 | 查找与合并均摊 O(α(n)) |
| [邻接表图 Graph](Graph.h) | 有向边和无向边，BFS、DFS、Kahn 拓扑排序、Dijkstra | 遍历与拓扑排序 O(V + E)，Dijkstra O(V + E log(E + 1)) |
| [树状数组 FenwickTree](FenwickTree.h) | `lowbit` 确定覆盖区间，两次前缀和得到区间和 | 单点增加、前缀和、区间和 O(log n)，空间 O(n) |
| [线段树 SegmentTree](SegmentTree.h) | 数组表示区间树，相邻子区间合并 | 建树 O(n)，单点赋值、区间求和 O(log n)，空间 O(n) |

`h` 是树高，`L` 是输入的字节数，`V` 和 `E` 是顶点数和边数，无向边在邻接表中按两个方向记录，自环记录一次。线段树当前实现单点赋值与区间求和。图按顶点值定位顶点会线性扫描，最短路结果按顶点加入顺序排列，不可达距离是正无穷。

## 接口约定

- `Array<T, N>` 要求 `N > 0`。经 `operator[]` 访问数组或双端队列时需要有效下标。`at()` 和空队列读取等带检查的操作会在非法访问时抛出 `std::out_of_range`。动态数组和双端队列扩容后，需要重新取得旧元素的引用。
- 链表迭代器支持范围遍历。双链表的 `erase(pos)` 和 `moveToFront(pos)` 都接收本链表的非尾后迭代器。单步后退要求迭代器指向有效节点。
- `HashMap::find` 返回值的指针，未命中时返回 `nullptr`。`HashMap::insert` 在键已存在时返回 `false`，`set` 会更新旧值，`operator[]` 遇到缺失键会插入默认值。比较相等的键应产生相同哈希值。哈希映射的交换和赋值，以及二叉搜索树的交换和赋值，需要可无异常交换的自定义哈希、相等或比较器。
- 二叉树的 `setLeft` 和 `setRight` 接收当前树的父节点。通过这两个接口改动子树可同步更新节点计数。搜索树以比较器判定重复值。堆和优先队列默认 `std::less<T>` 为大顶堆，换成 `std::greater<T>` 为小顶堆。
- 图需要先添加顶点，再添加有限的非负权边。含环时拓扑排序返回 `false`，输出可能包含已经处理的顶点。
- 两种区间结构都用 0 起始下标和半开区间 `[first, last)`，空区间返回零。选用能够容纳区间和的数值类型。树状数组的 `add(i, delta)` 是增量更新，线段树的 `set(i, value)` 是赋值更新。

## 和 Hot 100 一起练

1. 读 [Vector.h](Vector.h) 和 [SinglyLinkedList.h](SinglyLinkedList.h)，跟着画出一次扩容和一次链表反转。解释为什么尾插是均摊 O(1)，以及反转为什么必须先保存下一个节点。
2. 学 [HashMap.h](HashMap.h)、[Stack.h](Stack.h)、[Queue.h](Queue.h) 和 [BinaryHeap.h](BinaryHeap.h)，对应两数之和、有效括号、层序遍历和第 K 大元素。先画一次哈希冲突，再看扩桶时节点如何重连。
3. 学 [BinaryTree.h](BinaryTree.h)、[Graph.h](Graph.h) 和 [DisjointSet.h](DisjointSet.h)，对应二叉树遍历、岛屿数量和课程表。先用手跑一遍完整的访问顺序，再写题。
4. 最后对比普通搜索树、AVL 树和红黑树在有序输入后的行为，再用同一组单点更新和查询理解两种区间结构。
