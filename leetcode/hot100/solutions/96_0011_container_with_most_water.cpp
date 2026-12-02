// 11. 盛最多水的容器
// https://leetcode.cn/problems/container-with-most-water/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 按柱高从高到低处理，与已见的最远端点配对。O(n log n)。
    int maxArea1(ds::Vector<int>& height) {
        ds::Vector<int> order(height.size());
        study::writeSequence(order.begin(), order.end(), 0);
        study::mergeSort(order.begin(), order.end(), [&](int a, int b) { return height[a] > height[b]; });
        int left = order.front(), right = left, best = 0;
        for (int index : order) {
            best = study::maxValue(best, height[index] * study::maxValue(index - left, right - index));
            left = study::minValue(left, index);
            right = study::maxValue(right, index);
        }
        return best;
    }

    // 当前较短一端限制面积，移动它才能找到更高候选。
    int maxArea2(ds::Vector<int>& height) {
        int left = 0, right = static_cast<int>(height.size()) - 1;
        int best = 0;
        while (left < right) {
            best = study::maxValue(best, (right - left) * study::minValue(height[left], height[right]));
            if (height[left] <= height[right]) ++left;
            else --right;
        }
        return best;
    }

    int maxArea(ds::Vector<int>& height) {
        return maxArea2(height);
    }
};
