// 347. 前 K 个高频元素
// https://leetcode.cn/problems/top-k-frequent-elements/

#include <cstddef>

#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/PriorityQueue.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 频次哈希加大小为 k 的小顶堆。
    ds::Vector<int> topKFrequent1(ds::Vector<int>& nums, int k) {
        ds::HashMap<int, int> counts;
        for (int value : nums) ++counts[value];
        using Entry = study::Pair<int, int>;
        ds::PriorityQueue<Entry, study::Greater<Entry>> top;
        counts.forEach([&](int value, int count) {
            top.push({count, value});
            if (top.size() > static_cast<std::size_t>(k)) top.pop();
        });
        ds::Vector<int> result;
        while (!top.empty()) {
            result.push_back(top.top().second);
            top.pop();
        }
        return result;
    }

    // 频次的上界为数组长度，用桶倒序取出 k 项。
    ds::Vector<int> topKFrequent2(ds::Vector<int>& nums, int k) {
        ds::HashMap<int, int> counts;
        for (int value : nums) ++counts[value];
        ds::Vector<ds::Vector<int>> buckets(nums.size() + 1);
        counts.forEach([&](int value, int count) {
            buckets[count].push_back(value);
        });
        ds::Vector<int> result;
        for (int count = static_cast<int>(nums.size()); count > 0 && k > 0; --count) {
            for (int value : buckets[count]) {
                result.push_back(value);
                if (--k == 0) break;
            }
        }
        return result;
    }

    ds::Vector<int> topKFrequent(ds::Vector<int>& nums, int k) {
        return topKFrequent2(nums, k);
    }
};
