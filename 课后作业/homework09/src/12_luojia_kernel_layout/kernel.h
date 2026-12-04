#ifndef LUOJIA_KERNEL_H
#define LUOJIA_KERNEL_H

namespace luojia {
namespace kernel {

const char* mmName();
int mmTick();
const char* schedName();
int schedTick();
void printLayout();

}  // namespace kernel
}  // namespace luojia

#endif
