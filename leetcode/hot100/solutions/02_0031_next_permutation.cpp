// 31. 下一个排列
// https://leetcode.cn/problems/next-permutation/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 找到能变大的最右位置。用动态数组收集后缀，归并排序后寻找后继。
    // 这是 O(n) 额外空间的对照版，题目要求原地时选方法 2。
    void nextPermutation1(ds::Vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        if (n < 2) return;

        int largest = nums.back();
        int pivot = n - 2;
        while (pivot >= 0 && nums[pivot] >= largest) {
            largest = nums[pivot--];
        }

        ds::Vector<int> suffix;
        for (int i = pivot + 1; i < n; ++i) suffix.push_back(nums[i]);
        study::mergeSort(suffix.begin(), suffix.end());
        if (pivot >= 0) {
            int* successor = study::upperBound(suffix.begin(), suffix.end(), nums[pivot]);
            // successor 前面的元素都不大于原枢轴，因此换完后后缀仍有序。
            study::swapValues(nums[pivot], *successor);
        }
        for (int i = pivot + 1; i < n; ++i) nums[i] = suffix[i - pivot - 1];
    }

    // 找到最长非递增后缀，其前一位是枢轴。换上最小的大数，再反转后缀。
    void nextPermutation2(ds::Vector<int>& nums) {
        int pivot = static_cast<int>(nums.size()) - 2;
        while (pivot >= 0 && nums[pivot] >= nums[pivot + 1]) --pivot;
        if (pivot >= 0) {
            int successor = static_cast<int>(nums.size()) - 1;
            while (nums[successor] <= nums[pivot]) --successor;
            study::swapValues(nums[pivot], nums[successor]);
        } else {
            pivot = -1;
        }
        study::reverse(nums.begin() + (pivot + 1), nums.end());
    }

    void nextPermutation(ds::Vector<int>& nums) {
        nextPermutation2(nums);
    }
};
