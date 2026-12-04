// 静态数据成员：声明、定义、初始化的三个位置
#include <iostream>

class Demo {
public:
    static int declaredOnly;              // ① 类内声明，未初始化
    static int initializedOut;            // ① 类内声明
    inline static int inlineInit = 30;    // ③ C++17：类内定义并初始化
    static constexpr int kConst = 40;     // ③ C++17：constexpr 静态成员隐式 inline

    static const int* address() { return &declaredOnly; }
};

int Demo::declaredOnly;                   // ② 类外定义，未写初值 -> 零初始化
int Demo::initializedOut = 20;            // ② 类外定义 + 初始化

int main() {
    std::cout << "declaredOnly（只定义未初始化）= " << Demo::declaredOnly << "\n";
    std::cout << "initializedOut（类外初始化）  = " << Demo::initializedOut << "\n";
    std::cout << "inlineInit（C++17 类内定义）  = " << Demo::inlineInit << "\n";
    std::cout << "kConst（constexpr 类内）      = " << Demo::kConst << "\n";
    std::cout << "declaredOnly 的地址 = "
              << static_cast<const void*>(Demo::address()) << "\n";

    Demo::inlineInit += 1;                // 所有对象共享，直接改类内定义的那一份
    std::cout << "修改后 inlineInit = " << Demo::inlineInit << "\n";

    std::cout << "规则：类内 static 是声明；类外 `类型 类名::成员;` 是定义；"
                 "C++17 可用 inline static 在类内一步完成定义和初始化。\n";
    return 0;
}
