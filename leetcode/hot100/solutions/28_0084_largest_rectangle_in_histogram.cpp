// 84. 柱状图中最大的矩形
// https://leetcode.cn/problems/largest-rectangle-in-histogram/

#include "../../../data_structures/Stack.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 两遍跳表式回溯，找每根柱子左右最近的严格更低柱子。
    int largestRectangleArea1(ds::Vector<int>& heights) {
        int n = static_cast<int>(heights.size());
        ds::Vector<int> left(n), right(n);
        for (int i = 0; i < n; ++i) {
            int before = i - 1;
            while (before >= 0 && heights[before] >= heights[i]) before = left[before];
            left[i] = before;
        }
        int best = 0;
        for (int i = n - 1; i >= 0; --i) {
            int after = i + 1;
            while (after < n && heights[after] >= heights[i]) after = right[after];
            right[i] = after;
            best = study::maxValue(best, heights[i] * (after - left[i] - 1));
        }
        return best;
    }

    // 连续递增的柱子入栈，遇到更矮的柱子就结算弹出项的宽度。
    int largestRectangleArea2(ds::Vector<int>& heights) {
        ds::Stack<int> increasing;
        int n = static_cast<int>(heights.size()), best = 0;
        for (int i = 0; i <= n; ++i) {
            int current = i == n ? 0 : heights[i];
            while (!increasing.empty() && heights[increasing.top()] > current) {
                int height = heights[increasing.top()];
                increasing.pop();
                int left = increasing.empty() ? -1 : increasing.top();
                best = study::maxValue(best, height * (i - left - 1));
            }
            if (i < n) increasing.push(i);
        }
        return best;
    }

    int largestRectangleArea(ds::Vector<int>& heights) {
        return largestRectangleArea2(heights);
    }
};
