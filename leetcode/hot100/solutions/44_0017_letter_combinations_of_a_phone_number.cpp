// 17. 电话号码的字母组合
// https://leetcode.cn/problems/letter-combinations-of-a-phone-number/

#include <cstddef>
#include <utility>

#include "../../../data_structures/Array.h"
#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 逐位扩展所有已有前缀。
    ds::Vector<ds::String> letterCombinations1(ds::String digits) {
        if (digits.empty()) return {};
        const ds::Array<ds::String, 8> letters{"abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
        ds::Vector<ds::String> combinations{""};
        for (char digit : digits) {
            ds::Vector<ds::String> next;
            for (const auto& prefix : combinations)
                for (char letter : letters[digit - '2']) next.push_back(prefix + letter);
            combinations = std::move(next);
        }
        return combinations;
    }

    // 深搜逐位写入同一个缓冲区，只有完整结果才拷贝。
    ds::Vector<ds::String> letterCombinations2(ds::String digits) {
        if (digits.empty()) return {};
        const ds::Array<ds::String, 8> letters{"abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
        ds::Vector<ds::String> combinations;
        ds::String path(digits.size(), ' ');
        const auto visit = [&](const auto& self, std::size_t i) -> void {
            if (i == digits.size()) {
                combinations.push_back(path);
                return;
            }
            for (char letter : letters[digits[i] - '2']) {
                path[i] = letter;
                self(self, i + 1);
            }
        };
        visit(visit, 0);
        return combinations;
    }

    ds::Vector<ds::String> letterCombinations(ds::String digits) {
        return letterCombinations2(std::move(digits));
    }
};
