// 49. 字母异位词分组
// https://leetcode.cn/problems/group-anagrams/

#include <cstddef>

#include "../../../data_structures/Array.h"
#include "../../../data_structures/HashMap.h"
#include "../../../data_structures/String.h"
#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 排序后的字节序列作为键。归并是这里自己的实现。
    ds::Vector<ds::Vector<ds::String>> groupAnagrams1(ds::Vector<ds::String>& strs) {
        ds::HashMap<ds::String, std::size_t, ds::StringHash> index;
        ds::Vector<ds::Vector<ds::String>> groups;
        for (const auto& word : strs) {
            auto key = word;
            study::mergeSort(key.begin(), key.end());
            append(index, groups, key, word);
        }
        return groups;
    }

    // 固定 26 个计数直接作键。Array::operator== 逐项比较。
    ds::Vector<ds::Vector<ds::String>> groupAnagrams2(ds::Vector<ds::String>& strs) {
        ds::HashMap<Counts, std::size_t, CountsHash> index;
        ds::Vector<ds::Vector<ds::String>> groups;
        for (const auto& word : strs) {
            Counts key{};
            for (char letter : word) ++key[letter - 'a'];
            append(index, groups, key, word);
        }
        return groups;
    }

    ds::Vector<ds::Vector<ds::String>> groupAnagrams(ds::Vector<ds::String>& strs) {
        return groupAnagrams2(strs);
    }

private:
    using Counts = ds::Array<int, 26>;

    struct CountsHash {
        std::size_t operator()(const Counts& counts) const {
            std::size_t hash = 2166136261u;
            for (int count : counts) {
                hash ^= static_cast<std::size_t>(count);
                hash *= 16777619u;
            }
            return hash;
        }
    };

    template <typename Key, typename Hash>
    static void append(ds::HashMap<Key, std::size_t, Hash>& index,
                       ds::Vector<ds::Vector<ds::String>>& groups,
                       const Key& key, const ds::String& word) {
        if (const std::size_t* found = index.find(key)) {
            groups[*found].push_back(word);
            return;
        }
        index.insert(key, groups.size());
        groups.push_back({word});
    }
};
