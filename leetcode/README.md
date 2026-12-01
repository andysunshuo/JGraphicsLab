# LeetCode C++ 练习

每道题一个 `.cpp`，文件名用「四位题号_英文题名」，例如 `0001_two_sum.cpp`。文件开头记录题目链接、简短题意和约束。`Solution` 保留 LeetCode 的函数签名，`main()` 放可直接运行的示例和边界用例。练习时填写 `Solution`，提交到 LeetCode 时复制 `Solution` 和所需的头文件。

## 在 Visual Studio 里运行

1. 通过 **文件 → 打开 → 文件夹** 打开 `JGraphicsLab` 根目录，等待 CMake 配置完成。
2. 第一次可选 `leetcode_template.exe` 作为启动项。以后用题目对应的目标，例如 `leetcode_0001_two_sum.exe`。
3. 打开题目的 `.cpp`，在 `Solution` 中写代码。按 `Ctrl+F5` 查看控制台的 PASS 或 FAIL，按 `F5` 进入调试，可在函数里打断点。

新题按约定命名后会成为独立目标。若启动项列表尚未出现新题，重新配置 CMake 缓存。
