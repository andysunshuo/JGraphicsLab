// 394. 字符串解码
// https://leetcode.cn/problems/decode-string/

#include <cstddef>
#include <utility>

#include "../../../data_structures/Stack.h"
#include "../../../data_structures/String.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 递归解析每一层括号，回到上一层时乘上重复次数。
    ds::String decodeString1(ds::String s) {
        std::size_t position = 0;
        const auto read = [&](const auto& self) -> ds::String {
            ds::String result;
            while (position < s.size() && s[position] != ']') {
                char c = s[position];
                if (c < '0' || c > '9') {
                    result += c;
                    ++position;
                    continue;
                }
                int count = 0;
                while (s[position] >= '0' && s[position] <= '9')
                    count = count * 10 + (s[position++] - '0');
                ++position; // '['
                auto segment = self(self);
                ++position; // ']'
                while (count-- > 0) result += segment;
            }
            return result;
        };
        return read(read);
    }

    // 显式栈记录进入括号前的前缀和这一层的重复次数。
    ds::String decodeString2(ds::String s) {
        ds::Stack<study::Pair<ds::String, int>> pending;
        ds::String current;
        int count = 0;
        for (char c : s) {
            if (c >= '0' && c <= '9') {
                count = count * 10 + c - '0';
            } else if (c == '[') {
                pending.emplace(std::move(current), count);
                current.clear();
                count = 0;
            } else if (c == ']') {
                auto [prefix, times] = std::move(pending.top());
                pending.pop();
                while (times-- > 0) prefix += current;
                current = std::move(prefix);
            } else {
                current += c;
            }
        }
        return current;
    }

    ds::String decodeString(ds::String s) {
        return decodeString2(std::move(s));
    }
};
