#include <iostream>
#include <string>
#include <utility>

class Student {
protected:
    std::string name_;

public:
    explicit Student(std::string name) : name_(std::move(name)) {}
    virtual ~Student() = default;

    virtual void display() const {
        std::cout << "Student::display " << name_ << '\n';
    }

    void category() const {  // 非虚函数：静态绑定
        std::cout << "Student::category（非虚）" << '\n';
    }
};

class Undergraduate : public Student {
public:
    explicit Undergraduate(std::string name) : Student(std::move(name)) {}

    void display() const override {
        std::cout << "Undergraduate::display " << name_ << '\n';
    }

    void category() const {  // 同名隐藏，不是 override
        std::cout << "Undergraduate::category（非虚，隐藏）" << '\n';
    }
};

class Graduate : public Student {
public:
    explicit Graduate(std::string name) : Student(std::move(name)) {}

    void display() const override {
        std::cout << "Graduate::display " << name_ << '\n';
    }
};

int main() {
    std::cout << "[1] Student 值对象：s.display()\n";
    Student s("张三");
    s.display();

    std::cout << "\n[2] Undergraduate 值对象：u.display()\n";
    Undergraduate u("李四");
    u.display();

    std::cout << "\n[3] 基类指针指向 Undergraduate：p->display()\n";
    Student* p = &u;
    p->display();

    std::cout << "\n[4] 基类引用绑定 Graduate：r.display()\n";
    Graduate g("王五");
    Student& r = g;
    r.display();

    std::cout << "\n[5] 基类指针调用非虚函数：p->category()\n";
    p->category();

    std::cout << "\n说明：第 1、2 次是静态类型与动态类型相同的直接调用；"
                 "第 3、4 次通过基类指针/引用触发动态绑定；\n"
                 "第 5 次 category 不是虚函数，只看指针的静态类型 Student*，"
                 "所以输出 Student 版本。\n";
    return 0;
}
