// 416. 分割等和子集
// https://leetcode.cn/problems/partition-equal-subset-sum/

#include <cstdint>

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 0/1 背包。容量逆序更新保证每个数至多使用一次。
    bool canPartition1(ds::Vector<int>& nums) {
        int sum = study::sum(nums.begin(), nums.end());
        if (sum % 2) return false;
        int target = sum / 2;
        ds::Vector<bool> reachable(target + 1);
        reachable[0] = true;
        for (int value : nums) {
            for (int total = target; total >= value; --total)
                reachable[total] = reachable[total] || reachable[total - value];
        }
        return reachable[target];
    }

    // 每个 64 位块保存 64 个可达状态。高位块先更新，保证每个数只用一次。
    bool canPartition2(ds::Vector<int>& nums) {
        int sum = study::sum(nums.begin(), nums.end());
        if (sum % 2) return false;
        const int target = sum / 2;
        constexpr int bitsPerWord = 64;
        const int lastWord = target / bitsPerWord;
        ds::Vector<std::uint64_t> reachable(lastWord + 1, 0);
        reachable[0] = 1;
        for (int value : nums) {
            const int wordShift = value / bitsPerWord;
            const int bitShift = value % bitsPerWord;
            for (int word = lastWord; word >= wordShift; --word) {
                const int source = word - wordShift;
                std::uint64_t moved = reachable[source] << bitShift;
                if (bitShift != 0 && source > 0) {
                    moved |= reachable[source - 1] >> (bitsPerWord - bitShift);
                }
                reachable[word] |= moved;
            }
        }
        return (reachable[lastWord] >> (target % bitsPerWord) & 1u) != 0;
    }

    bool canPartition(ds::Vector<int>& nums) {
        return canPartition2(nums);
    }
};
