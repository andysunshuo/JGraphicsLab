// 20. 有效的括号
// https://leetcode.cn/problems/valid-parentheses/

#include <cstddef>
#include <utility>

#include "../../../data_structures/Stack.h"
#include "../../../data_structures/String.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 递归解析括号组。遇见左括号就递归，出栈时核对对应的右括号。
    bool isValid1(ds::String s) {
        const auto match = [](char c) -> char {
            if (c == '(') return ')';
            if (c == '[') return ']';
            if (c == '{') return '}';
            return '\0';
        };
        std::size_t index = 0;
        const auto parse = [&](const auto& self, char closing) -> bool {
            while (index < s.size()) {
                char c = s[index++];
                char expected = match(c);
                if (expected) {
                    if (!self(self, expected)) return false;
                } else {
                    return c == closing;
                }
            }
            return closing == '\0';
        };
        return parse(parse, '\0') && index == s.size();
    }

    // 显式栈保存后续应该遇到的右括号。
    bool isValid2(ds::String s) {
        ds::Stack<char> expected;
        for (char c : s) {
            switch (c) {
            case '(': expected.push(')'); break;
            case '[': expected.push(']'); break;
            case '{': expected.push('}'); break;
            default:
                if (expected.empty() || expected.top() != c) return false;
                expected.pop();
            }
        }
        return expected.empty();
    }

    bool isValid(ds::String s) {
        return isValid2(std::move(s));
    }
};
