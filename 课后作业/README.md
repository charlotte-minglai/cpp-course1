# 课后作业

《高级语言程序设计（C++语言）》课后作业，共 36 次。每次作业对应一张任务卡，文件夹按任务卡编号顺序排列，`题目.png` 为原始题目。

每次作业按任务卡分为「基础题（必做）」「进阶题（熟练）」「挑战题（拓展）」三档，全部作答；可运行的编程题放在该次作业的 `src/` 下，每个题目一个独立目录，均已用 MinGW-w64 g++ 8.1.0（`-std=c++17`）编译并实际运行。

## 作业索引

| 序号 | 主题 | 文件夹 |
| --- | --- | --- |
| 01 | inline 基础与优化对比 | [homework01](homework01) |
| 02 | 基础 I/O 与格式控制 | [homework02](homework02) |
| 03 | C++ 词法与标识符 | [homework03](homework03) |
| 04 | 类型辨识与简单表达式 | [homework04](homework04) |
| 05 | constexpr 基础与编译期计算 | [homework05](homework05) |
| 06 | 分支、循环与基础结构实战 | [homework06](homework06) |
| 07 | 类与对象入门（Clock） | [homework07](homework07) |
| 08 | 地址、字节序与类型认知 | [homework08](homework08) |
| 09 | 作用域、生存期与可见性 | [homework09](homework09) |
| 10 | 类型别名、auto 与 decltype | [homework10](homework10) |
| 11 | 静态数据成员与静态成员函数 | [homework11](homework11) |
| 12 | 函数基础、递归与引用 | [homework12](homework12) |
| 13 | 命名空间与枚举 | [homework13](homework13) |
| 14 | 常对象、常成员与 const 正确性 | [homework14](homework14) |
| 15 | 多文件结构与预处理 | [homework15](homework15) |
| 16 | SavingsAccount 综合实践 | [homework16](homework16) |
| 17 | 数组 | [homework17](homework17) |
| 18 | 指针与 C 字符串 | [homework18](homework18) |
| 19 | 动态内存管理 | [homework19](homework19) |
| 20 | vector 容器 | [homework20](homework20) |
| 21 | 继承与派生基础 | [homework21](homework21) |
| 22 | 继承方式与访问控制 | [homework22](homework22) |
| 23 | 类型兼容与对象切片 | [homework23](homework23) |
| 24 | 多继承与虚基类 | [homework24](homework24) |
| 25 | 继承综合：线性方程组 | [homework25](homework25) |
| 26 | 继承综合：账户类层次 | [homework26](homework26) |
| 27 | 多态与动态绑定 | [homework27](homework27) |
| 28 | 运算符重载 | [homework28](homework28) |
| 29 | 虚函数 | [homework29](homework29) |
| 30 | 抽象类与纯虚函数 | [homework30](homework30) |
| 31 | RTTI 与 dynamic_cast | [homework31](homework31) |
| 32 | 函数模板与类模板 | [homework32](homework32) |
| 33 | 线性表、栈与队列 | [homework33](homework33) |
| 34 | 查找与排序 | [homework34](homework34) |
| 35 | 容器与 Array 类 | [homework35](homework35) |
| 36 | 模板特化与元编程 | [homework36](homework36) |

## 编译与运行

单个源文件：

```bash
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK main.cpp -o app.exe
./app.exe
```

多文件题目进入对应目录，把所有 `.cpp` 一起编译：

```bash
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
```

`-fexec-charset=GBK` 用于让中文在 Windows 控制台正常显示。需要标准输入的题目，示例输入见各次作业 README 的「运行结果」，部分目录另附 `input.txt`。

在仓库根目录可一键编译并运行全部课后作业程序：

```bash
bash 课后作业/verify_all.sh
```

脚本会跳过 `*_compile_error*` / `*link_error*` 等故意失败的演示目录，并读取 `expected_exit.txt` 处理按设计返回非 0 的程序。
