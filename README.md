# 高级语言程序设计（C++语言）作业仓库

2026—2027 学年第一学期《高级语言程序设计（C++语言）》课程作业，包含**实验作业**、**课后作业**、**学习日志**与**大作业**四部分。

## 作业入口

### 一、实验作业（`实验/`）

| 实验 | 文件夹 | 主题 | 源码 | 实验报告 |
| --- | --- | --- | --- | --- |
| 第一次 | [实验/work1](实验/work1) | C++ 简单程序设计 | [src](实验/work1/src) | [docx](实验/work1/report/2025302183225_徐维鑫_第一次实验报告.docx) / [PDF](实验/work1/report/2025302183225_徐维鑫_第一次实验报告.pdf) |
| 第二次 | [实验/work2](实验/work2) | 函数的使用与 IDE 调试 | [src](实验/work2/src) | [docx](实验/work2/report/2025302183225_徐维鑫_第二次实验报告.docx) / [PDF](实验/work2/report/2025302183225_徐维鑫_第二次实验报告.pdf) |
| 第三次 | [实验/work3](实验/work3) | 数据的共享与保护 | [src](实验/work3/src) | [docx](实验/work3/report/2025302183225_徐维鑫_第三次实验报告.docx) / [PDF](实验/work3/report/2025302183225_徐维鑫_第三次实验报告.pdf) |
| 第四次 | [实验/work4](实验/work4) | 数组、指针和字符串 | [src](实验/work4/src) | [docx](实验/work4/report/2025302183225_徐维鑫_第四次实验报告.docx) / [PDF](实验/work4/report/2025302183225_徐维鑫_第四次实验报告.pdf) |
| 第五次 | [实验/work5](实验/work5) | 类的继承 | [src](实验/work5/src) | [docx](实验/work5/report/2025302183225_徐维鑫_第五次实验报告.docx) / [PDF](实验/work5/report/2025302183225_徐维鑫_第五次实验报告.pdf) |
| 第六次 | [实验/work6](实验/work6) | 多态性 | [src](实验/work6/src) | [docx](实验/work6/report/2025302183225_徐维鑫_第六次实验报告.docx) / [PDF](实验/work6/report/2025302183225_徐维鑫_第六次实验报告.pdf) |

### 二、课后作业（`课后作业/`）

共 36 次，按任务卡编号顺序排列。每次作业分为基础题（必做）、进阶题（熟练）、挑战题（拓展）三档，全部作答；编程题源码与运行结果见各次作业的 `README.md` 和 `src/`。

[→ 查看课后作业总索引](课后作业/README.md)

### 三、学习日志（`学习日志/`）

按课后作业的 36 讲顺序，每讲一份学习日志，总结该讲的知识板块、完成的练习、收获与易错点，并链接到对应作业目录。

[→ 查看学习日志总索引](学习日志/README.md)

### 四、大作业（`大作业/`）

《高级语言程序设计综合实验》第 11 题课程设计——**珞珈智行 · 武汉大学校园配送机器人系统**（三人小组合作，徐维鑫负责任务簿、多站配送、统计实验与 C4–C6 批量导入合并、限时多站配送、等待分布分析）。项目使用 C++17、MSVC 与 GDI+，覆盖三个学部的 1～5 台机器人协同配送、A* / BFS / Dijkstra 选路对比和实验报表。

[→ 查看大作业说明](大作业/README.md)

## 仓库结构

```text
cpp-course1/
├── README.md
├── .gitignore
├── .vscode/                      # VSCode 构建与 gdb 调试配置
├── 实验/
│   ├── work1/                    # 第一次实验：C++ 简单程序设计
│   │   ├── README.md             # 实验说明
│   │   ├── src/                  # 22 个独立程序
│   │   ├── screenshots/          # 运行截图
│   │   └── report/               # 实验报告 docx / pdf
│   ├── work2/                    # 第二次实验：函数与 IDE 调试
│   ├── work3/                    # 第三次实验：数据的共享与保护
│   ├── work4/                    # 第四次实验：数组、指针和字符串
│   ├── work5/                    # 第五次实验：类的继承
│   └── work6/                    # 第六次实验：多态性
├── 课后作业/
│   ├── README.md                 # 36 次课后作业索引
│   ├── _模板与规范.md            # 作业整理规范
│   ├── homework01/               # inline 基础与优化对比
│   │   ├── 题目.png              # 原始任务卡
│   │   ├── README.md             # 三档题目答案
│   │   └── src/                  # 可运行程序
│   ├── homework02/               # 基础 I/O 与格式控制
│   ├── ...
│   └── homework36/               # 模板特化与元编程
├── 学习日志/
│   ├── README.md                 # 学习日志总索引（36 讲）
│   ├── 第01讲-inline基础与优化对比.md
│   ├── 第02讲-基础IO与格式控制.md
│   ├── ...
│   └── 第36讲-模板特化与元编程.md
└── 大作业/                       # 程序设计大作业：珞珈智行校园配送机器人系统
    ├── README.md                 # 项目说明与操作入口
    ├── build.bat                 # MSVC 构建脚本
    ├── src/                      # C++17 源码
    ├── include/                  # 头文件
    ├── tests/                    # 测试程序
    ├── data/                     # 地图与订单数据
    └── docs/                     # 演示、分工、数据与贡献记录
```

## 编译与运行

环境：Windows 11 + MinGW-w64 GCC 8.1.0。

实验作业以 C++11 为主，课后作业统一使用 C++17：

```bash
# 单文件
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK main.cpp -o app.exe
./app.exe

# 多文件（在同一题目目录下）
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

`-fexec-charset=GBK` 用于让中文在 Windows 控制台正常显示。

实验 work3、work4、work6 使用多文件结构，需要把同一题目目录下的所有 `.cpp` 一起编译。例如：

```bash
cd 实验/work3/src/01_static_data_member
g++ -std=c++11 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

`06_friend_classes` 必须把 `XYZ.cpp` 与 `main.cpp` 一起编译；work4 的 `10_bank_account` 需要同时编译 `date.cpp`、`account.cpp`、`main.cpp`；work6 的 `01_trapz_integration` 需要 `Trapzint.cpp` 与 `intmain.cpp` 一起编译，`02_bank_account_polymorphism` 需要同时编译 `date.cpp`、`account.cpp`、`savingsaccount.cpp`、`creditaccount.cpp`、`main.cpp`。

大作业使用 MSVC（需安装 Visual Studio 的“使用 C++ 的桌面开发”工作负载），在 `大作业/` 目录下执行：

```powershell
.\build.bat
.\Luojia_Team.exe
```

## 在 VSCode 中调试

用 VSCode 打开本仓库，安装 `C/C++` 扩展后：

- 打开某个 `.cpp` 文件，按 `F9` 在行号左侧设置断点；
- 按 `F5` 选择“g++ 调试当前文件”，会自动编译并启动 gdb；
- `F10` 逐过程、`F11` 逐语句、`Shift+F11` 跳出函数、`Shift+F5` 停止；
- 在左侧“变量 → 局部”或“监视”中查看变量值。

`launch.json` 中的 `miDebuggerPath` 默认指向 `D:/mingw64/bin/gdb.exe`，如编译器安装位置不同请自行修改。

注意：`F5` 默认只编译当前 `.cpp` 文件，多文件程序如果只编译 `main.cpp` 会在链接阶段报 `undefined reference`；调试前请先在命令行用 `g++ *.cpp` 生成可执行文件，或把 `tasks.json` 的编译参数改成该目录下的所有 `.cpp`。

## 基本信息

| 项目 | 内容 |
| --- | --- |
| 姓名 | 徐维鑫 |
| 学号 | 2025302183225 |
| 学院 | 人工智能学院 |
| 专业 | 人工智能专业 |
| 指导老师 | 丁建立 |

仓库地址：<https://github.com/charlotte-minglai/cpp-course1>
