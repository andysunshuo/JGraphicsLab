#include <iostream>

class Solution {
public:
    int solve(int input) {
        // 写新题时换成 LeetCode 给出的函数签名，再补上自己的实现。
        return input;
    }
};

int main() {
    Solution solution;
    const int expected = 42;
    const int actual = solution.solve(42);

    if (actual != expected) {
        std::cerr << "FAIL: expected " << expected << ", got " << actual << '\n';
        return 1;
    }

    std::cout << "PASS: template example\n";
    return 0;
}
