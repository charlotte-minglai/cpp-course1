// 5 道“读程序写输出”题：每段独立运行，输出与 README 中的预测对照
#include <iostream>
#include <vector>

// ---------- 第 1 段：值传递 ----------
void modifyValue(int x) {
    x = 100;
    std::cout << "  函数内 x = " << x << "\n";
}

void snippet1() {
    int a = 1;
    std::cout << "第 1 段：调用前 a = " << a << "\n";
    modifyValue(a);
    std::cout << "第 1 段：调用后 a = " << a << "\n";
}

// ---------- 第 2 段：默认参数与重载 ----------
int add(int a, int b = 10) { return a + b; }

void snippet2() {
    std::cout << "第 2 段：add(5) = " << add(5)
              << "，add(5, 3) = " << add(5, 3) << "\n";
}

// ---------- 第 3 段：静态局部变量 ----------
int nextId() {
    static int id = 0;
    return ++id;
}

void snippet3() {
    std::cout << "第 3 段：nextId() = " << nextId()
              << "，再次 nextId() = " << nextId()
              << "，第三次 = " << nextId() << "\n";
}

// ---------- 第 4 段：递归阶乘 ----------
unsigned long long factorial(int n) {
    if (n <= 1) return 1;          // 递归出口
    return static_cast<unsigned long long>(n) * factorial(n - 1);
}

void snippet4() {
    std::cout << "第 4 段：factorial(5) = " << factorial(5) << "\n";
}

// ---------- 第 5 段：返回引用 ----------
int& elementAt(std::vector<int>& v, int index) {
    return v[index];               // 返回的是元素的引用，不是副本
}

void snippet5() {
    std::vector<int> v{10, 20, 30};
    int& r = elementAt(v, 1);
    r = 99;
    std::cout << "第 5 段：修改后 v = " << v[0] << ", " << v[1] << ", " << v[2] << "\n";
}

int main() {
    snippet1();
    snippet2();
    snippet3();
    snippet4();
    snippet5();
    return 0;
}
