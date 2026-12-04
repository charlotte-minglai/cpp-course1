// 基础题 3：用 16 进制打印变量地址
#include <iomanip>
#include <iostream>

int main() {
    int a = 10;
    int b = 20;
    int arr[3] = {1, 2, 3};
    double d = 3.14;

    // 取地址得到 T*，转成 const void* 才能按“地址”输出；
    // 若直接输出 int*，会被当成 C 字符串指针。
    std::cout << std::hex << std::showbase << std::uppercase;

    std::cout << "&a      = " << static_cast<const void*>(&a) << '\n';
    std::cout << "&b      = " << static_cast<const void*>(&b) << '\n';
    std::cout << "&d      = " << static_cast<const void*>(&d) << '\n';
    std::cout << "&arr[0] = " << static_cast<const void*>(&arr[0]) << '\n';
    std::cout << "&arr[1] = " << static_cast<const void*>(&arr[1]) << '\n';
    std::cout << "&arr[2] = " << static_cast<const void*>(&arr[2]) << '\n';

    // 相邻元素的地址差等于元素大小
    unsigned char* p0 = reinterpret_cast<unsigned char*>(&arr[0]);
    unsigned char* p1 = reinterpret_cast<unsigned char*>(&arr[1]);
    std::cout << std::dec << "\n&arr[1] - &arr[0] = " << (p1 - p0)
              << " 字节，恰好是 sizeof(int) = " << sizeof(int) << '\n';

    // 用指针打印同一对象的地址，结果相同
    int* pa = &a;
    std::cout << std::hex << "通过指针输出 pa = " << static_cast<const void*>(pa)
              << "，*pa = " << std::dec << *pa << '\n';

    std::cout << "数组首地址 arr 与 &arr[0] 相同："
              << std::hex << static_cast<const void*>(arr) << " / "
              << static_cast<const void*>(&arr[0]) << std::dec << '\n';
    return 0;
}
