// 739. 每日温度
// https://leetcode.cn/problems/daily-temperatures/

#include "../../../data_structures/Stack.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 从尾到头。下一天不够暖时，用它的答案跨过一段。
    ds::Vector<int> dailyTemperatures1(ds::Vector<int>& temperatures) {
        int n = static_cast<int>(temperatures.size());
        ds::Vector<int> wait(n);
        for (int i = n - 2; i >= 0; --i) {
            int next = i + 1;
            while (next < n && temperatures[next] <= temperatures[i]) {
                if (!wait[next]) {
                    next = n;
                    break;
                }
                next += wait[next];
            }
            if (next < n) wait[i] = next - i;
        }
        return wait;
    }

    // 单调栈保存尚未遇到更暖一天的下标。遇到更高值时依次结算。
    ds::Vector<int> dailyTemperatures2(ds::Vector<int>& temperatures) {
        ds::Vector<int> wait(temperatures.size());
        ds::Stack<int> pending;
        for (int day = 0; day < static_cast<int>(temperatures.size()); ++day) {
            while (!pending.empty() && temperatures[day] > temperatures[pending.top()]) {
                int previous = pending.top();
                pending.pop();
                wait[previous] = day - previous;
            }
            pending.push(day);
        }
        return wait;
    }

    ds::Vector<int> dailyTemperatures(ds::Vector<int>& temperatures) {
        return dailyTemperatures2(temperatures);
    }
};
