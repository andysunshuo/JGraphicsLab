// 155. 最小栈
// https://leetcode.cn/problems/min-stack/

#include "../../../data_structures/Stack.h"

namespace ds = jgl::ds;

// 数据栈和最小值栈分开。相等的最小值重复入栈。
class MinStack1 {
public:
    void push(int val) {
        values_.push(val);
        if (minima_.empty() || val <= minima_.top()) minima_.push(val);
    }

    void pop() {
        if (values_.top() == minima_.top()) minima_.pop();
        values_.pop();
    }

    int top() const { return values_.top(); }
    int getMin() const { return minima_.top(); }

private:
    ds::Stack<int> values_;
    ds::Stack<int> minima_;
};

// 单栈保存与旧最小值的差。负差表示这次 push 刷新了最小值。
class MinStack2 {
public:
    void push(int val) {
        if (differences_.empty()) minimum_ = val;
        const long long difference = static_cast<long long>(val) - minimum_;
        differences_.push(difference);
        if (difference < 0) minimum_ = val;
    }

    void pop() {
        const long long difference = differences_.top();
        differences_.pop();
        if (difference < 0) minimum_ -= difference;
    }

    int top() const {
        const long long difference = differences_.top();
        return static_cast<int>(difference < 0 ? minimum_ : minimum_ + difference);
    }

    int getMin() const { return static_cast<int>(minimum_); }

private:
    long long minimum_ = 0;
    ds::Stack<long long> differences_;
};

class MinStack : public MinStack1 {};
