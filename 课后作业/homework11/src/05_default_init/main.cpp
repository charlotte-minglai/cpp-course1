// 静态数据成员未显式初始化时，默认初值与全局变量一致
#include <iostream>

// 全局变量：静态存储期，未初始化 -> 零初始化
int gInt;
double gDouble;
int* gPtr;

class Probe {
public:
    static int sInt;          // 只声明
    static double sDouble;
    static int* sPtr;
    static int sExplicit;     // 显式初始化
};

// 类外定义但不写初值 -> 零初始化
int Probe::sInt;
double Probe::sDouble;
int* Probe::sPtr;
int Probe::sExplicit = 7;     // 显式初始化覆盖零值

int main() {
    std::cout << "全局 int      gInt    = " << gInt << "\n";
    std::cout << "全局 double   gDouble = " << gDouble << "\n";
    std::cout << "全局 指针     gPtr    = " << static_cast<void*>(gPtr) << "\n";

    std::cout << "静态成员 int  sInt    = " << Probe::sInt << "\n";
    std::cout << "静态成员 double sDouble = " << Probe::sDouble << "\n";
    std::cout << "静态成员 指针 sPtr    = " << static_cast<void*>(Probe::sPtr) << "\n";
    std::cout << "显式初始化的 sExplicit = " << Probe::sExplicit << "\n";

    std::cout << "结论：两者都具有静态存储期，未显式初始化时都先做零初始化；"
                 "差别在作用域、访问控制和初始化顺序，而不是默认值。\n";
    std::cout << "注意：函数内的自动变量 int x; 不保证为 0，读取它是未定义行为；"
                 "本程序不演示这种危险操作。\n";
    return 0;
}
