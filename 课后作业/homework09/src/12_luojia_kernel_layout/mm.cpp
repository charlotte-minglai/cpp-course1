// 内存管理模块：文件作用域 + 内部链接的计数器
#include "kernel.h"

namespace luojia {
namespace kernel {

static int callCount = 0;      // 文件作用域，static 使其只在 mm.cpp 内可见

const char* mmName() { return "mm（内存管理）"; }

int mmTick() { return ++callCount; }

}  // namespace kernel
}  // namespace luojia
