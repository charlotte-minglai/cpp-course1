// static 数据成员 vs C 语言全局变量的封装性
#include <iostream>

// C 风格全局变量：任何能看到这个文件的代码都能改
int globalCounter = 0;

void carelessReset() {
    globalCounter = -999;      // 没有任何权限检查
}

// 类的私有静态成员：只能通过公有接口修改
class SafeCounter {
private:
    static int counter;        // 私有，外部不可见
public:
    static void add(int n) {
        if (n > 0) counter += n;   // 可以在接口里维护不变量
    }
    static void reset() { counter = 0; }
    static int value() { return counter; }
};

int SafeCounter::counter = 0;

int main() {
    std::cout << "全局变量初始值 = " << globalCounter << "\n";
    globalCounter = 100;                  // 任意函数/语句都能直接改
    std::cout << "直接赋值后 = " << globalCounter << "\n";
    carelessReset();
    std::cout << "被 carelessReset 改成 = " << globalCounter << "\n";

    SafeCounter::add(10);
    SafeCounter::add(-5);                 // 非法值被接口挡掉
    std::cout << "SafeCounter 加 10、再加 -5 后 = " << SafeCounter::value() << "\n";
    SafeCounter::reset();
    std::cout << "reset 后 = " << SafeCounter::value() << "\n";

    // globalCounter = -1;  // 合法，编译器不会阻止
    // SafeCounter::counter = -1;  // 编译错误：private

    std::cout << "封装性差异：全局变量谁都能改，无法维护不变量；"
                 "私有静态成员只能走公有接口，类可以校验输入。\n";
    return 0;
}
