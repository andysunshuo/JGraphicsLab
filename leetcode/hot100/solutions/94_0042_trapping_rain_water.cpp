// 42. 接雨水
// https://leetcode.cn/problems/trapping-rain-water/

#include "../../../data_structures/Stack.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 单调栈按水平层结算积水。O(n) 时间和空间。
    int trap1(ds::Vector<int>& height) {
        ds::Stack<int> walls;
        int water = 0;
        for (int right = 0; right < static_cast<int>(height.size()); ++right) {
            while (!walls.empty() && height[walls.top()] < height[right]) {
                int bottom = walls.top();
                walls.pop();
                if (walls.empty()) break;
                int left = walls.top();
                water += (right - left - 1) * (study::minValue(height[left], height[right]) - height[bottom]);
            }
            walls.push(right);
        }
        return water;
    }

    // 两侧双指针，先结算已知挡板较低的一侧。O(1) 空间。
    int trap2(ds::Vector<int>& height) {
        int left = 0, right = static_cast<int>(height.size()) - 1;
        int leftMax = 0, rightMax = 0, water = 0;
        while (left <= right) {
            if (leftMax <= rightMax) {
                leftMax = study::maxValue(leftMax, height[left]);
                water += leftMax - height[left++];
            } else {
                rightMax = study::maxValue(rightMax, height[right]);
                water += rightMax - height[right--];
            }
        }
        return water;
    }

    int trap(ds::Vector<int>& height) {
        return trap2(height);
    }
};
