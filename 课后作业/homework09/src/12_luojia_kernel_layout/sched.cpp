// 调度模块：同样使用文件作用域的 static 计数器，与 mm.cpp 同名互不冲突
#include "kernel.h"

namespace luojia {
namespace kernel {

static int callCount = 0;      // 内部链接：链接器看不到它，不会与 mm.cpp 冲突

const char* schedName() { return "sched（进程调度）"; }

int schedTick() { return ++callCount; }

}  // namespace kernel
}  // namespace luojia
