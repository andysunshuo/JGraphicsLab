// 32. 最长有效括号
// https://leetcode.cn/problems/longest-valid-parentheses/

#include <utility>
#include <initializer_list>

#include "../../../data_structures/Stack.h"
#include "../../../data_structures/String.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 栈底是最后一个未配对右括号的位置，其余项是待匹配左括号。
    int longestValidParentheses1(ds::String s) {
        ds::Stack<int> pending;
        pending.push(-1);
        int best = 0;
        for (int i = 0; i < static_cast<int>(s.size()); ++i) {
            if (s[i] == '(') {
                pending.push(i);
            } else {
                pending.pop();
                if (pending.empty()) pending.push(i);
                else best = study::maxValue(best, i - pending.top());
            }
        }
        return best;
    }

    // 双向计数，分别处理右括号过多和左括号过多的截断。O(1) 空间。
    int longestValidParentheses2(ds::String s) {
        int n = static_cast<int>(s.size()), best = 0;
        for (int direction : {1, -1}) {
            int first = 0, second = 0;
            char opening = direction == 1 ? '(' : ')';
            for (int i = direction == 1 ? 0 : n - 1; i >= 0 && i < n; i += direction) {
                if (s[i] == opening) ++first;
                else ++second;
                if (first == second) best = study::maxValue(best, 2 * first);
                else if (second > first) first = second = 0;
            }
        }
        return best;
    }

    int longestValidParentheses(ds::String s) {
        return longestValidParentheses2(std::move(s));
    }
};
