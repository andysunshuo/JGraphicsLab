// 215. 数组中的第 K 个最大元素
// https://leetcode.cn/problems/kth-largest-element-in-an-array/

#include <cstddef>
#include <cstdint>

#include "../../../data_structures/PriorityQueue.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 大小为 k 的小顶堆。O(n log k)，保留输入。
    int findKthLargest1(ds::Vector<int>& nums, int k) {
        ds::PriorityQueue<int, study::Greater<int>> top;
        for (int value : nums) {
            top.push(value);
            if (top.size() > static_cast<std::size_t>(k)) top.pop();
        }
        return top.top();
    }

    // 随机三路快速选择。相等段一次排除，期望 O(n)，原地修改。
    int findKthLargest2(ds::Vector<int>& nums, int k) {
        int first = 0, last = static_cast<int>(nums.size()) - 1;
        int target = last + 1 - k;
        std::uint32_t state = 0x713d8be5u;
        while (first < last) {
            // xorshift32：用三次异或移位生成下一次枢轴的下标。
            state ^= state << 13;
            state ^= state >> 17;
            state ^= state << 5;
            const auto width = static_cast<std::uint32_t>(last - first + 1);
            int pivot = nums[first + static_cast<int>(state % width)];
            int low = first, scan = first, high = last;
            while (scan <= high) {
                if (nums[scan] < pivot) study::swapValues(nums[low++], nums[scan++]);
                else if (nums[scan] > pivot) study::swapValues(nums[scan], nums[high--]);
                else ++scan;
            }
            if (target < low) last = low - 1;
            else if (target > high) first = high + 1;
            else return pivot;
        }
        return nums[first];
    }

    int findKthLargest(ds::Vector<int>& nums, int k) {
        return findKthLargest2(nums, k);
    }
};
