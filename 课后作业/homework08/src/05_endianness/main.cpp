// 进阶题 2：字节序查看程序
// 用 unsigned char* 逐字节读取一个 32 位整数的内存布局。
#include <cstdint>
#include <iomanip>
#include <iostream>

void dump_bytes(const char* label, std::uint32_t value) {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(&value);
    std::cout << label << " = 0x" << std::hex << std::uppercase << std::setw(8)
              << std::setfill('0') << value << std::dec << "，内存字节（低地址 -> 高地址）：";
    for (std::size_t i = 0; i < sizeof(value); ++i) {
        std::cout << "0x" << std::hex << std::uppercase << std::setw(2)
                  << std::setfill('0') << static_cast<int>(p[i]) << ' ';
    }
    std::cout << std::dec << '\n';
}

int main() {
    std::uint32_t v = 0x01020304u;
    dump_bytes("0x01020304", v);
    dump_bytes("0x12345678", 0x12345678u);
    dump_bytes("1", 1u);

    // 判定方法：最低地址存放的是最低有效字节 => 小端
    std::uint32_t one = 1;
    unsigned char first = *reinterpret_cast<unsigned char*>(&one);
    std::cout << "\n整数 1 的最低地址字节 = " << static_cast<int>(first) << " -> "
              << (first == 1 ? "小端序（Little Endian）" : "大端序（Big Endian）")
              << '\n';

    std::cout << "解释：x86-64 采用小端序，0x01020304 在内存中是 04 03 02 01。\n";
    return 0;
}
