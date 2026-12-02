// 4. 寻找两个正序数组的中位数
// https://leetcode.cn/problems/median-of-two-sorted-arrays/

#include <cstddef>
#include <limits>

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 归并到中间位置即可。O(m+n) 对照版，额外空间 O(1)。
    double findMedianSortedArrays1(ds::Vector<int>& nums1, ds::Vector<int>& nums2) {
        std::size_t total = nums1.size() + nums2.size();
        std::size_t first = 0, second = 0;
        int previous = 0, current = 0;
        for (std::size_t i = 0; i <= total / 2; ++i) {
            previous = current;
            if (second == nums2.size() || (first < nums1.size() && nums1[first] <= nums2[second]))
                current = nums1[first++];
            else
                current = nums2[second++];
        }
        return total % 2 ? current : (static_cast<double>(previous) + current) / 2;
    }

    // 二分短数组的切分线，让两边的所有元素分别 <= 和 >= 中位数。
    double findMedianSortedArrays2(ds::Vector<int>& nums1, ds::Vector<int>& nums2) {
        if (nums1.size() > nums2.size()) return findMedianSortedArrays2(nums2, nums1);
        int m = static_cast<int>(nums1.size()), n = static_cast<int>(nums2.size());
        int left = 0, right = m;
        while (left <= right) {
            int a = left + (right - left) / 2;
            int b = (m + n + 1) / 2 - a;
            int aLeft = a ? nums1[a - 1] : std::numeric_limits<int>::lowest();
            int bLeft = b ? nums2[b - 1] : std::numeric_limits<int>::lowest();
            int aRight = a < m ? nums1[a] : std::numeric_limits<int>::max();
            int bRight = b < n ? nums2[b] : std::numeric_limits<int>::max();
            if (aLeft > bRight) right = a - 1;
            else if (bLeft > aRight) left = a + 1;
            else {
                int lower = study::maxValue(aLeft, bLeft);
                if ((m + n) % 2) return lower;
                return (static_cast<double>(lower) + study::minValue(aRight, bRight)) / 2;
            }
        }
        return 0;
    }

    double findMedianSortedArrays(ds::Vector<int>& nums1, ds::Vector<int>& nums2) {
        return findMedianSortedArrays2(nums1, nums2);
    }
};
