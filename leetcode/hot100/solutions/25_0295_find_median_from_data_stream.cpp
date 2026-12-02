// 295. 数据流的中位数
// https://leetcode.cn/problems/find-median-from-data-stream/

#include <cstddef>

#include "../../../data_structures/PriorityQueue.h"
#include "../../../data_structures/RedBlackTree.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

// 红黑树按 (数值, 插入序号) 排序，序号使重复值成为不同的键。
class MedianFinder1 {
public:
    void addNum(int num) {
        const Key inserted{num, values_.size()};
        values_.insert(inserted);
        const auto count = values_.size();
        if (count == 1) {
            middle_ = inserted;
        } else if (count % 2 == 0) {
            // 新规模为偶数时，上中位数的下标加一。
            if (middle_ < inserted) middle_ = *values_.nextAfter(middle_);
            lowerMiddle_ = values_.previousBefore(middle_)->first;
        } else if (inserted < middle_) {
            middle_ = *values_.previousBefore(middle_);
        }
    }

    double findMedian() const {
        if (values_.size() % 2) return middle_.first;
        return (static_cast<double>(lowerMiddle_) + middle_.first) / 2;
    }

private:
    using Key = study::Pair<int, std::size_t>;
    ds::RedBlackTree<Key> values_;
    Key middle_{};
    int lowerMiddle_ = 0;
};

// 大顶堆保存前半，小顶堆保存后半。通过迁移堆顶维持平衡。
class MedianFinder2 {
public:
    void addNum(int num) {
        if (lower_.empty() || num <= lower_.top()) lower_.push(num);
        else upper_.push(num);

        if (lower_.size() > upper_.size() + 1) {
            upper_.push(lower_.top());
            lower_.pop();
        } else if (upper_.size() > lower_.size()) {
            lower_.push(upper_.top());
            upper_.pop();
        }
    }

    double findMedian() const {
        if (lower_.size() > upper_.size()) return lower_.top();
        return (static_cast<double>(lower_.top()) + upper_.top()) / 2;
    }

private:
    ds::PriorityQueue<int> lower_;
    ds::PriorityQueue<int, study::Greater<int>> upper_;
};

class MedianFinder : public MedianFinder2 {};
