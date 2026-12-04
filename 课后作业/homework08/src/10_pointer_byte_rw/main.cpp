// 挑战题 3：用指针强转逐字节读写对象
// unsigned char* 可以合法地查看任意对象的内存表示（C++ 允许 char/unsigned char 别名）。
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>

void print_bytes(const std::uint32_t& value) {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(&value);
    std::cout << "值 = 0x" << std::hex << std::uppercase << std::setw(8)
              << std::setfill('0') << value << "，字节：";
    for (int i = 0; i < 4; ++i) {
        std::cout << std::setw(2) << static_cast<int>(p[i]) << ' ';
    }
    std::cout << std::dec << '\n';
}

int main() {
    std::uint32_t value = 0x12345678u;
    std::cout << "初始：";
    print_bytes(value);

    // 读取最低地址的字节（小端下是最低有效字节 0x78）
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
    std::cout << "bytes[0] = 0x" << std::hex << std::uppercase
              << static_cast<int>(bytes[0]) << std::dec
              << "（小端序下是低 8 位）\n";

    // 通过字节指针改写对象：只改最低地址字节
    bytes[0] = 0xAA;
    std::cout << "写入 bytes[0] = 0xAA 后：";
    print_bytes(value);

    // 改最高地址字节
    bytes[3] = 0x99;
    std::cout << "写入 bytes[3] = 0x99 后：";
    print_bytes(value);

    // 反向：从字节数组拼出一个整数
    unsigned char raw[4] = {0x78, 0x56, 0x34, 0x12};
    std::uint32_t rebuilt = 0;
    std::memcpy(&rebuilt, raw, sizeof(rebuilt));
    std::cout << "\n字节 [78 56 34 12] 按本机字节序解释为 0x"
              << std::hex << std::uppercase << rebuilt << std::dec << '\n';

    std::cout << "1.0f 按字节打印（IEEE-754 表示）：";
    float f = 1.0f;
    const unsigned char* fp = reinterpret_cast<const unsigned char*>(&f);
    for (int i = 0; i < 4; ++i) {
        std::cout << std::hex << std::setw(2) << std::setfill('0')
                  << static_cast<int>(fp[i]) << ' ';
    }
    std::cout << std::dec << "（1.0f 的 IEEE-754 表示为 3F800000）\n";
    return 0;
}
