// 121. 买卖股票的最佳时机
// https://leetcode.cn/problems/best-time-to-buy-and-sell-stock/

#include "../../../data_structures/Vector.h"
#include "../StudyAlgorithms.h"

namespace ds = jgl::ds;
namespace study = jgl::study;

class Solution {
public:
    // 最大子数组思路，连续价格差之和等于交易收益。
    int maxProfit1(ds::Vector<int>& prices) {
        int ending = 0, best = 0;
        for (int i = 1; i < static_cast<int>(prices.size()); ++i) {
            ending = study::maxValue(0, ending + prices[i] - prices[i - 1]);
            best = study::maxValue(best, ending);
        }
        return best;
    }

    // 边扫描边记录最低买入价，每天尝试卖出。
    int maxProfit2(ds::Vector<int>& prices) {
        int lowest = prices.front(), best = 0;
        for (int price : prices) {
            best = study::maxValue(best, price - lowest);
            lowest = study::minValue(lowest, price);
        }
        return best;
    }

    int maxProfit(ds::Vector<int>& prices) {
        return maxProfit2(prices);
    }
};
