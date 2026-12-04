// 友元函数、友元成员函数、友元类的差异
#include <iostream>

class Box;

void peek(const Box& b);          // 普通全局函数，稍后被 Box 声明为友元

class Inspector {                 // 整个类被 Box 声明为友元
public:
    int inspect(const Box& b);
};

class Auditor {                   // 只有 read 这一个成员被 Box 声明为友元
public:
    int read(const Box& b);
};

class Box {
private:
    int secret = 42;
    int hidden = 7;

    friend void peek(const Box& b);              // 友元函数
    friend class Inspector;                      // 友元类
    friend int Auditor::read(const Box& b);      // 友元成员函数
public:
    int width = 10;
};

void peek(const Box& b) {
    std::cout << "友元函数 peek 读到 secret = " << b.secret << "\n";
}

int Inspector::inspect(const Box& b) {
    // 友元类的所有成员函数都能访问 Box 的私有成员
    return b.secret + b.hidden;
}

int Auditor::read(const Box& b) {
    // 只有 read 是友元；Auditor 的其他成员函数没有这个权限
    return b.secret;
}

class Stranger {
public:
    int tryRead(const Box& b) {
        // return b.secret;   // 编译错误：不是友元，不能访问私有成员
        return b.width;        // 公有成员可以访问
    }
};

int main() {
    Box box;
    peek(box);

    Inspector inspector;
    std::cout << "友元类 Inspector::inspect 读到 secret + hidden = "
              << inspector.inspect(box) << "\n";

    Auditor auditor;
    std::cout << "友元成员 Auditor::read 读到 secret = " << auditor.read(box) << "\n";

    Stranger stranger;
    std::cout << "非友元 Stranger 只能读公有 width = " << stranger.tryRead(box) << "\n";

    std::cout << "结论：友元是单向的（Box 授权给别人），也不传递"
                 "（Inspector 的友元身份不会传给它的朋友）。\n";
    return 0;
}
