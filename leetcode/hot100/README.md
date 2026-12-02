# LeetCode Hot 100 多解索引

按[力扣官方 Hot 100](https://leetcode.cn/studyplan/top-100-liked/)倒序排列。文件名的第一段是练习顺序，第二段是力扣题号。每题至少两种解法，共 202 种 C++ 实现。

## 在 VS 里跟到实现

每个题解在文件顶部直接引用它用到的 [仓库数据结构](../../data_structures/README.md)。`ds` 代表 `jgl::ds`，`study` 代表 `jgl::study`。在 Visual Studio 把光标放到 `find`、`push` 或 `mergeSort` 上按 F12，就能跳到定义。归并排序、二分、反转等公共算法的循环都在 [StudyAlgorithms.h](StudyAlgorithms.h)。

| 题目 | 从题解跟到哪里 |
| --- | --- |
| [1. 两数之和](solutions/100_0001_two_sum.cpp) | `twoSum1` 用 `Vector` 遍历，`twoSum2` 从 `HashMap::find` 跟到桶链，`twoSum3` 从 `mergeSort` 跟到归并 |
| [239. 滑动窗口最大值](solutions/90_0239_sliding_window_maximum.cpp) | `PriorityQueue` 查过期堆顶，或用 `Deque` 维护单调队列的候选下标 |
| [146. LRU 缓存](solutions/66_0146_lru_cache.cpp) | `HashMap` 定位节点，`DoublyLinkedList::moveToFront` 改写前后指针 |
| [295. 数据流的中位数](solutions/25_0295_find_median_from_data_stream.cpp) | `RedBlackTree` 找中位数的前驱和后继，或用两个 `PriorityQueue` 维护左右半区 |
| [208. 实现 Trie](solutions/47_0208_implement_trie_prefix_tree.cpp) | 固定 `Array` 分支或已有的 `Trie`，两种都接收仓库的 `String` |

- 编号函数是不同解法，`Solution` 里无编号的方法调用一个默认版本。设计题使用 `LRUCache1`、`LRUCache2` 这类编号类。比较会修改数组、网格或链接的解法时，每种方法准备各自的原始输入。
- 题解的数组和字符串使用 `ds::Vector` 和 `ds::String`。链表和树题直接按 [本地节点声明](solutions/NodeTypes.h) 操作指针。`std::move` 只用于标记可以转移所有权的对象，`std::numeric_limits` 用于读整数边界。
- 这些源文件以仓库中的类型和头文件为入口。要向力扣提交，需要将签名适配为力扣要求的类型，并带上用到的实现。已有练习稿在 [练习入口](../README.md)。

## 题目索引

| 倒序 | 题目 | C++ 参考解 |
| ---: | --- | --- |
| 01 | 287. 寻找重复数 | [打开源码](solutions/01_0287_find_the_duplicate_number.cpp) |
| 02 | 31. 下一个排列 | [打开源码](solutions/02_0031_next_permutation.cpp) |
| 03 | 75. 颜色分类 | [打开源码](solutions/03_0075_sort_colors.cpp) |
| 04 | 169. 多数元素 | [打开源码](solutions/04_0169_majority_element.cpp) |
| 05 | 136. 只出现一次的数字 | [打开源码](solutions/05_0136_single_number.cpp) |
| 06 | 72. 编辑距离 | [打开源码](solutions/06_0072_edit_distance.cpp) |
| 07 | 1143. 最长公共子序列 | [打开源码](solutions/07_1143_longest_common_subsequence.cpp) |
| 08 | 5. 最长回文子串 | [打开源码](solutions/08_0005_longest_palindromic_substring.cpp) |
| 09 | 64. 最小路径和 | [打开源码](solutions/09_0064_minimum_path_sum.cpp) |
| 10 | 62. 不同路径 | [打开源码](solutions/10_0062_unique_paths.cpp) |
| 11 | 32. 最长有效括号 | [打开源码](solutions/11_0032_longest_valid_parentheses.cpp) |
| 12 | 416. 分割等和子集 | [打开源码](solutions/12_0416_partition_equal_subset_sum.cpp) |
| 13 | 152. 乘积最大子数组 | [打开源码](solutions/13_0152_maximum_product_subarray.cpp) |
| 14 | 300. 最长递增子序列 | [打开源码](solutions/14_0300_longest_increasing_subsequence.cpp) |
| 15 | 139. 单词拆分 | [打开源码](solutions/15_0139_word_break.cpp) |
| 16 | 322. 零钱兑换 | [打开源码](solutions/16_0322_coin_change.cpp) |
| 17 | 279. 完全平方数 | [打开源码](solutions/17_0279_perfect_squares.cpp) |
| 18 | 198. 打家劫舍 | [打开源码](solutions/18_0198_house_robber.cpp) |
| 19 | 118. 杨辉三角 | [打开源码](solutions/19_0118_pascals_triangle.cpp) |
| 20 | 70. 爬楼梯 | [打开源码](solutions/20_0070_climbing_stairs.cpp) |
| 21 | 763. 划分字母区间 | [打开源码](solutions/21_0763_partition_labels.cpp) |
| 22 | 45. 跳跃游戏 II | [打开源码](solutions/22_0045_jump_game_ii.cpp) |
| 23 | 55. 跳跃游戏 | [打开源码](solutions/23_0055_jump_game.cpp) |
| 24 | 121. 买卖股票的最佳时机 | [打开源码](solutions/24_0121_best_time_to_buy_and_sell_stock.cpp) |
| 25 | 295. 数据流的中位数 | [打开源码](solutions/25_0295_find_median_from_data_stream.cpp) |
| 26 | 347. 前 K 个高频元素 | [打开源码](solutions/26_0347_top_k_frequent_elements.cpp) |
| 27 | 215. 数组中的第 K 个最大元素 | [打开源码](solutions/27_0215_kth_largest_element_in_an_array.cpp) |
| 28 | 84. 柱状图中最大的矩形 | [打开源码](solutions/28_0084_largest_rectangle_in_histogram.cpp) |
| 29 | 739. 每日温度 | [打开源码](solutions/29_0739_daily_temperatures.cpp) |
| 30 | 394. 字符串解码 | [打开源码](solutions/30_0394_decode_string.cpp) |
| 31 | 155. 最小栈 | [打开源码](solutions/31_0155_min_stack.cpp) |
| 32 | 20. 有效的括号 | [打开源码](solutions/32_0020_valid_parentheses.cpp) |
| 33 | 4. 寻找两个正序数组的中位数 | [打开源码](solutions/33_0004_median_of_two_sorted_arrays.cpp) |
| 34 | 153. 寻找旋转排序数组中的最小值 | [打开源码](solutions/34_0153_find_minimum_in_rotated_sorted_array.cpp) |
| 35 | 33. 搜索旋转排序数组 | [打开源码](solutions/35_0033_search_in_rotated_sorted_array.cpp) |
| 36 | 34. 在排序数组中查找元素的第一个和最后一个位置 | [打开源码](solutions/36_0034_find_first_and_last_position_of_element_in_sorted_array.cpp) |
| 37 | 74. 搜索二维矩阵 | [打开源码](solutions/37_0074_search_a_2d_matrix.cpp) |
| 38 | 35. 搜索插入位置 | [打开源码](solutions/38_0035_search_insert_position.cpp) |
| 39 | 51. N 皇后 | [打开源码](solutions/39_0051_n_queens.cpp) |
| 40 | 131. 分割回文串 | [打开源码](solutions/40_0131_palindrome_partitioning.cpp) |
| 41 | 79. 单词搜索 | [打开源码](solutions/41_0079_word_search.cpp) |
| 42 | 22. 括号生成 | [打开源码](solutions/42_0022_generate_parentheses.cpp) |
| 43 | 39. 组合总和 | [打开源码](solutions/43_0039_combination_sum.cpp) |
| 44 | 17. 电话号码的字母组合 | [打开源码](solutions/44_0017_letter_combinations_of_a_phone_number.cpp) |
| 45 | 78. 子集 | [打开源码](solutions/45_0078_subsets.cpp) |
| 46 | 46. 全排列 | [打开源码](solutions/46_0046_permutations.cpp) |
| 47 | 208. 实现 Trie (前缀树) | [打开源码](solutions/47_0208_implement_trie_prefix_tree.cpp) |
| 48 | 207. 课程表 | [打开源码](solutions/48_0207_course_schedule.cpp) |
| 49 | 994. 腐烂的橘子 | [打开源码](solutions/49_0994_rotting_oranges.cpp) |
| 50 | 200. 岛屿数量 | [打开源码](solutions/50_0200_number_of_islands.cpp) |
| 51 | 124. 二叉树中的最大路径和 | [打开源码](solutions/51_0124_binary_tree_maximum_path_sum.cpp) |
| 52 | 236. 二叉树的最近公共祖先 | [打开源码](solutions/52_0236_lowest_common_ancestor_of_a_binary_tree.cpp) |
| 53 | 437. 路径总和 III | [打开源码](solutions/53_0437_path_sum_iii.cpp) |
| 54 | 105. 从前序与中序遍历序列构造二叉树 | [打开源码](solutions/54_0105_construct_binary_tree_from_preorder_and_inorder_traversal.cpp) |
| 55 | 114. 二叉树展开为链表 | [打开源码](solutions/55_0114_flatten_binary_tree_to_linked_list.cpp) |
| 56 | 199. 二叉树的右视图 | [打开源码](solutions/56_0199_binary_tree_right_side_view.cpp) |
| 57 | 230. 二叉搜索树中第 K 小的元素 | [打开源码](solutions/57_0230_kth_smallest_element_in_a_bst.cpp) |
| 58 | 98. 验证二叉搜索树 | [打开源码](solutions/58_0098_validate_binary_search_tree.cpp) |
| 59 | 108. 将有序数组转换为二叉搜索树 | [打开源码](solutions/59_0108_convert_sorted_array_to_binary_search_tree.cpp) |
| 60 | 102. 二叉树的层序遍历 | [打开源码](solutions/60_0102_binary_tree_level_order_traversal.cpp) |
| 61 | 543. 二叉树的直径 | [打开源码](solutions/61_0543_diameter_of_binary_tree.cpp) |
| 62 | 101. 对称二叉树 | [打开源码](solutions/62_0101_symmetric_tree.cpp) |
| 63 | 226. 翻转二叉树 | [打开源码](solutions/63_0226_invert_binary_tree.cpp) |
| 64 | 104. 二叉树的最大深度 | [打开源码](solutions/64_0104_maximum_depth_of_binary_tree.cpp) |
| 65 | 94. 二叉树的中序遍历 | [打开源码](solutions/65_0094_binary_tree_inorder_traversal.cpp) |
| 66 | 146. LRU 缓存 | [打开源码](solutions/66_0146_lru_cache.cpp) |
| 67 | 23. 合并 K 个升序链表 | [打开源码](solutions/67_0023_merge_k_sorted_lists.cpp) |
| 68 | 148. 排序链表 | [打开源码](solutions/68_0148_sort_list.cpp) |
| 69 | 138. 随机链表的复制 | [打开源码](solutions/69_0138_copy_list_with_random_pointer.cpp) |
| 70 | 25. K 个一组翻转链表 | [打开源码](solutions/70_0025_reverse_nodes_in_k_group.cpp) |
| 71 | 24. 两两交换链表中的节点 | [打开源码](solutions/71_0024_swap_nodes_in_pairs.cpp) |
| 72 | 19. 删除链表的倒数第 N 个结点 | [打开源码](solutions/72_0019_remove_nth_node_from_end_of_list.cpp) |
| 73 | 2. 两数相加 | [打开源码](solutions/73_0002_add_two_numbers.cpp) |
| 74 | 21. 合并两个有序链表 | [打开源码](solutions/74_0021_merge_two_sorted_lists.cpp) |
| 75 | 142. 环形链表 II | [打开源码](solutions/75_0142_linked_list_cycle_ii.cpp) |
| 76 | 141. 环形链表 | [打开源码](solutions/76_0141_linked_list_cycle.cpp) |
| 77 | 234. 回文链表 | [打开源码](solutions/77_0234_palindrome_linked_list.cpp) |
| 78 | 206. 反转链表 | [打开源码](solutions/78_0206_reverse_linked_list.cpp) |
| 79 | 160. 相交链表 | [打开源码](solutions/79_0160_intersection_of_two_linked_lists.cpp) |
| 80 | 240. 搜索二维矩阵 II | [打开源码](solutions/80_0240_search_a_2d_matrix_ii.cpp) |
| 81 | 48. 旋转图像 | [打开源码](solutions/81_0048_rotate_image.cpp) |
| 82 | 54. 螺旋矩阵 | [打开源码](solutions/82_0054_spiral_matrix.cpp) |
| 83 | 73. 矩阵置零 | [打开源码](solutions/83_0073_set_matrix_zeroes.cpp) |
| 84 | 41. 缺失的第一个正数 | [打开源码](solutions/84_0041_first_missing_positive.cpp) |
| 85 | 238. 除自身以外数组的乘积 | [打开源码](solutions/85_0238_product_of_array_except_self.cpp) |
| 86 | 189. 轮转数组 | [打开源码](solutions/86_0189_rotate_array.cpp) |
| 87 | 56. 合并区间 | [打开源码](solutions/87_0056_merge_intervals.cpp) |
| 88 | 53. 最大子数组和 | [打开源码](solutions/88_0053_maximum_subarray.cpp) |
| 89 | 76. 最小覆盖子串 | [打开源码](solutions/89_0076_minimum_window_substring.cpp) |
| 90 | 239. 滑动窗口最大值 | [打开源码](solutions/90_0239_sliding_window_maximum.cpp) |
| 91 | 560. 和为 K 的子数组 | [打开源码](solutions/91_0560_subarray_sum_equals_k.cpp) |
| 92 | 438. 找到字符串中所有字母异位词 | [打开源码](solutions/92_0438_find_all_anagrams_in_a_string.cpp) |
| 93 | 3. 无重复字符的最长子串 | [打开源码](solutions/93_0003_longest_substring_without_repeating_characters.cpp) |
| 94 | 42. 接雨水 | [打开源码](solutions/94_0042_trapping_rain_water.cpp) |
| 95 | 15. 三数之和 | [打开源码](solutions/95_0015_3sum.cpp) |
| 96 | 11. 盛最多水的容器 | [打开源码](solutions/96_0011_container_with_most_water.cpp) |
| 97 | 283. 移动零 | [打开源码](solutions/97_0283_move_zeroes.cpp) |
| 98 | 128. 最长连续序列 | [打开源码](solutions/98_0128_longest_consecutive_sequence.cpp) |
| 99 | 49. 字母异位词分组 | [打开源码](solutions/99_0049_group_anagrams.cpp) |
| 100 | 1. 两数之和 | [打开源码](solutions/100_0001_two_sum.cpp) |
