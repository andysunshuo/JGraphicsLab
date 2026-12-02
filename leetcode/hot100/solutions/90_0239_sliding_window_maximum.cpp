// 239. 滑动窗口最大值
// https://leetcode.cn/problems/sliding-window-maximum/

#include "../../../data_structures/Deque.h"
#include "../../../data_structures/PriorityQueue.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 最大堆按值选堆顶，遇到过期堆顶再删除。O(n log n)。
    ds::Vector<int> maxSlidingWindow1(ds::Vector<int>& nums, int k) {
        ds::PriorityQueue<study::Pair<int, int>> heap;
        ds::Vector<int> result;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            heap.push({nums[i], i});
            while (heap.top().second <= i - k) heap.pop();
            if (i + 1 >= k) result.push_back(heap.top().first);
        }
        return result;
    }

    // 单调双端队列保存候选位置。每个下标最多进出一次。
    ds::Vector<int> maxSlidingWindow2(ds::Vector<int>& nums, int k) {
        ds::Deque<int> queue;
        ds::Vector<int> result;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (!queue.empty() && queue.front() <= i - k) queue.pop_front();
            while (!queue.empty() && nums[queue.back()] <= nums[i]) queue.pop_back();
            queue.push_back(i);
            if (i + 1 >= k) result.push_back(nums[queue.front()]);
        }
        return result;
    }

    ds::Vector<int> maxSlidingWindow(ds::Vector<int>& nums, int k) {
        return maxSlidingWindow2(nums, k);
    }
};
