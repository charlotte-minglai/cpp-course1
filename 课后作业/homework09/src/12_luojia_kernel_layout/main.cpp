// 珞珈操作系统内核模块的目录结构草案（配合 README 中的说明）
#include <iostream>
#include "kernel.h"

namespace luojia {
namespace kernel {

void printLayout() {
    std::cout <<
        "luojia-kernel/\n"
        "  boot/                 启动与内存布局\n"
        "  arch/                 体系结构相关代码\n"
        "    x86_64/\n"
        "    riscv64/\n"
        "  kernel/\n"
        "    mm/                 内存管理模块\n"
        "      mm.h  mm.cpp\n"
        "    sched/              进程调度模块\n"
        "      sched.h  sched.cpp\n"
        "    fs/                 虚拟文件系统\n"
        "    drivers/            设备驱动\n"
        "  lib/                  内核公共库\n"
        "  include/              对外头文件\n"
        "  user/                 用户态初始化程序\n"
        "  tools/                构建与调试脚本\n";
}

}  // namespace kernel
}  // namespace luojia

int main() {
    using namespace luojia::kernel;

    printLayout();

    std::cout << "模块自检：\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << "  " << mmName() << " 第 " << mmTick() << " 次心跳\n";
    }
    for (int i = 0; i < 2; ++i) {
        std::cout << "  " << schedName() << " 第 " << schedTick() << " 次心跳\n";
    }

    std::cout << "mm.cpp 与 sched.cpp 各有一个 static int callCount，"
                 "因为内部链接而互不冲突。\n";
    return 0;
}
