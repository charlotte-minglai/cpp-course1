// 对比未限定作用域的 enum 与限定作用域的 enum class，并演示访问语法。
#include <iostream>

enum Color { RED, GREEN, BLUE };                       // 枚举名泄漏到外层作用域
enum class Direction { North, South, East, West };     // 枚举名被限定
enum class Status : unsigned char { Ok = 0, Error = 1 };
enum class Light { RED, GREEN };                       // 可与 Color 的 RED 同名

const char* directionName(Direction d) {
    switch (d) {
    case Direction::North: return "North";
    case Direction::South: return "South";
    case Direction::East:  return "East";
    case Direction::West:  return "West";
    }
    return "Unknown";
}

int main() {
    Color c = GREEN;                       // 未限定枚举：可直接使用枚举名
    int n = c;                             // 可隐式转换为整数
    std::cout << "enum Color GREEN = " << c << "，隐式转 int = " << n << '\n';

    Direction d = Direction::East;         // enum class：必须写 枚举名::枚举值
    std::cout << "enum class Direction::East -> " << directionName(d) << '\n';
    // int x = d;                          // 错误：不会隐式转换为 int
    int x = static_cast<int>(Direction::East);   // 必须显式转换
    std::cout << "static_cast<int>(Direction::East) = " << x << '\n';

    Status s = Status::Error;
    std::cout << "Status::Error = " << static_cast<int>(s)
              << "，底层类型大小 = " << sizeof(Status) << " 字节\n";

    Light l = Light::RED;                  // 不同 enum class 允许同名枚举值
    std::cout << "Light::RED = " << static_cast<int>(l)
              << "，Color 的 RED = " << RED << "，两者互不干扰\n";
    return 0;
}
