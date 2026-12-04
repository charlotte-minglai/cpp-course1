// 练习5：多继承且含有内嵌对象时的构造函数调用次序
// 顺序：先按基类声明顺序构造基类，再按成员声明顺序构造内嵌对象，
// 最后执行派生类构造函数体。初始化列表的书写顺序不改变这个次序。
#include <iostream>
using namespace std;

class B1 {
public:
    B1(int i) { cout << "constructing B1 " << i << endl; }
};

class B2 {
public:
    B2(int j) { cout << "constructing B2 " << j << endl; }
};

class B3 {
public:
    B3() { cout << "constructing B3 *" << endl; }
};

class C : public B2, public B1, public B3 {
public:
    C(int a, int b, int c, int d)
        : B1(a), memberB2(d), memberB1(c), B2(b) { }
private:
    B1 memberB1;
    B2 memberB2;
    B3 memberB3;
};

int main()
{
    C obj(1, 2, 3, 4);
    cin.ignore();
    return 0;
}
