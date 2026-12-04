// 例 8-4（虚函数）与例 8-5（虚析构）的“有/无 virtual”对照
// 8-4：同一个类层次、同一个 fun(Base1*) 调用，只差基类 display() 前是否写 virtual。
// 8-5：通过基类指针 delete 派生类对象，对比析构函数是否写 virtual。
#include <iostream>

using namespace std;

// ============ 例 8-4：基类 display 声明为 virtual ============
namespace with_virtual {

class Base1 {
public:
    virtual void display() const { cout << "Base1::display()" << endl; }
};

class Base2 : public Base1 {
public:
    void display() const override { cout << "Base2::display()" << endl; }
};

class Derived : public Base2 {
public:
    void display() const override { cout << "Derived::display()" << endl; }
};

// 形参是基类指针：有 virtual 时按对象的动态类型调用
void fun(Base1 *ptr) { ptr->display(); }

void run() {
    Base1 base1;
    Base2 base2;
    Derived derived;
    fun(&base1);
    fun(&base2);
    fun(&derived);
}

}  // namespace with_virtual

// ============ 例 8-4 的对照：同样的层次，但 display 不是 virtual ============
namespace without_virtual {

class Base1 {
public:
    void display() const { cout << "Base1::display()" << endl; }
};

class Base2 : public Base1 {
public:
    void display() const { cout << "Base2::display()" << endl; }
};

class Derived : public Base2 {
public:
    void display() const { cout << "Derived::display()" << endl; }
};

// 形参仍是 Base1*，但调用在编译期就按 Base1 静态绑定
void fun(Base1 *ptr) { ptr->display(); }

void run() {
    Base1 base1;
    Base2 base2;
    Derived derived;
    fun(&base1);
    fun(&base2);
    fun(&derived);
}

}  // namespace without_virtual

// ============ 例 8-5：析构函数加 virtual ============
namespace dtor_virtual {

class Base {
public:
    virtual ~Base() { cout << "  Base 析构（virtual）" << endl; }
};

class Derived : public Base {
public:
    Derived() { cout << "  Derived 构造" << endl; }
    ~Derived() override { cout << "  Derived 析构" << endl; }
};

void run() {
    Base *p = new Derived;
    delete p;  // 虚析构：先 Derived::~Derived，再 Base::~Base
}

}  // namespace dtor_virtual

// ============ 例 8-5 的对照：析构函数不加 virtual ============
namespace dtor_nonvirtual {

class Base {
public:
    ~Base() { cout << "  Base 析构（非 virtual）" << endl; }
};

class Derived : public Base {
public:
    Derived() { cout << "  Derived 构造" << endl; }
    ~Derived() { cout << "  Derived 析构" << endl; }
};

void run() {
    Base *p = new Derived;
    delete p;  // 只调用 Base::~Base，Derived::~Derived 不会执行（标准上属未定义行为）
}

}  // namespace dtor_nonvirtual

int main() {
    cout << "=== 例 8-4：display 是虚函数 ===" << endl;
    with_virtual::run();

    cout << "=== 例 8-4 对照：display 不是虚函数 ===" << endl;
    without_virtual::run();

    cout << "结论 1：virtual 让 fun() 中的调用推迟到运行期，按对象的真实类型分派；"
         << "没有 virtual 时三个调用全部绑定到 Base1::display()。" << endl;

    cout << "\n=== 例 8-5：析构函数是虚函数（virtual ~Base）===" << endl;
    dtor_virtual::run();

    cout << "=== 例 8-5 对照：析构函数不是虚函数（~Base）===" << endl;
    dtor_nonvirtual::run();

    cout << "结论 2：通过基类指针 delete 派生类对象时，基类析构必须是 virtual，"
         << "否则只执行基类析构，派生类的析构和资源释放被跳过。" << endl;
    return 0;
}
