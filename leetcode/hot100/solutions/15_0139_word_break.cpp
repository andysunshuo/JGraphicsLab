// 139. 单词拆分
// https://leetcode.cn/problems/word-break/

#include <cstddef>
#include <utility>

#include "../../../data_structures/Array.h"
#include "../../../data_structures/Queue.h"
#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // 把字符串位置当成图节点，找到字典单词就跳到该词末尾。
    bool wordBreak1(ds::String s, ds::Vector<ds::String>& wordDict) {
        ds::Vector<bool> seen(s.size() + 1);
        ds::Queue<std::size_t> pending;
        pending.enqueue(0);
        seen[0] = true;
        while (!pending.empty()) {
            auto first = pending.front();
            pending.dequeue();
            if (first == s.size()) return true;
            for (const auto& word : wordDict) {
                auto next = first + word.size();
                if (next <= s.size() && !seen[next] && s.matchesAt(first, word)) {
                    seen[next] = true;
                    pending.enqueue(next);
                }
            }
        }
        return false;
    }

    // 建 Trie，再从可分割前缀的末尾沿 Trie 扩展，遇到完整词标记新前缀。
    bool wordBreak2(ds::String s, ds::Vector<ds::String>& wordDict) {
        struct Entry {
            ds::Array<int, 26> children{};
            bool terminal = false;
        };
        ds::Vector<Entry> trie(1);
        for (const auto& word : wordDict) {
            int node = 0;
            for (char c : word) {
                int letter = c - 'a';
                if (trie[node].children[letter] == 0) {
                    trie[node].children[letter] = static_cast<int>(trie.size());
                    trie.emplace_back();
                }
                node = trie[node].children[letter];
            }
            trie[node].terminal = true;
        }
        ds::Vector<bool> reachable(s.size() + 1);
        reachable[0] = true;
        for (std::size_t first = 0; first < s.size(); ++first) {
            if (!reachable[first]) continue;
            int node = 0;
            for (std::size_t end = first; end < s.size(); ++end) {
                node = trie[node].children[s[end] - 'a'];
                if (node == 0) break;
                if (trie[node].terminal) reachable[end + 1] = true;
            }
        }
        return reachable.back();
    }

    bool wordBreak(ds::String s, ds::Vector<ds::String>& wordDict) {
        return wordBreak2(std::move(s), wordDict);
    }
};
