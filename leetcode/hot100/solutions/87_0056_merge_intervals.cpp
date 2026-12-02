// 56. 合并区间
// https://leetcode.cn/problems/merge-intervals/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 扫描线。相同坐标的起点排在终点之前，合并相接的闭区间。
    ds::Vector<ds::Vector<int>> merge1(ds::Vector<ds::Vector<int>>& intervals) {
        ds::Vector<study::Pair<int, int>> events;
        for (const auto& interval : intervals) {
            events.emplace_back(interval[0], -1);
            events.emplace_back(interval[1], 1);
        }
        study::mergeSort(events.begin(), events.end());
        ds::Vector<ds::Vector<int>> result;
        int active = 0, start = 0;
        for (const auto& [position, kind] : events) {
            if (active == 0) start = position;
            active -= kind;
            if (active == 0) result.push_back({start, position});
        }
        return result;
    }

    // 按左端点排序。当前区间只需和结果的最后一项比较。
    ds::Vector<ds::Vector<int>> merge2(ds::Vector<ds::Vector<int>>& intervals) {
        study::mergeSort(intervals.begin(), intervals.end(),
                         [](const auto& left, const auto& right) { return left[0] < right[0]; });
        ds::Vector<ds::Vector<int>> result;
        for (const auto& interval : intervals) {
            if (result.empty() || result.back()[1] < interval[0]) result.push_back(interval);
            else result.back()[1] = study::maxValue(result.back()[1], interval[1]);
        }
        return result;
    }

    ds::Vector<ds::Vector<int>> merge(ds::Vector<ds::Vector<int>>& intervals) {
        return merge2(intervals);
    }
};
