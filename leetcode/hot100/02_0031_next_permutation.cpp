// 31. 下一个排列
// https://leetcode.cn/problems/next-permutation/
// 原地生成字典序紧接在当前排列之后的排列。当前排列最大时回到最小排列。额外空间为 O(1)。

#include <vector>

class Solution {
public:
    void nextPermutation(std::vector<int>& nums) {
        // TODO 填写你的解法。
    }


        void gptnextPermutation(vector<int> &nums)
        {
            
            int n = nums.size();

            // Step 1: Find the pivot.
            int i = n - 2;

            while (i >= 0 && nums[i] >= nums[i + 1])
            {
                i--;
            }

            // Step 2: Find the successor.
            if (i >= 0)
            {

                int j = n - 1;

                while (nums[j] <= nums[i])
                {
                    j--;
                }

                swap(nums[i], nums[j]);
            }

            // Step 3: Reverse the suffix.
            reverse(nums.begin() + i + 1, nums.end());
        }
        void Reverse(std::vector<int>::iterator first, std::vector<int>::iterator second)
        {
            
        }

};
