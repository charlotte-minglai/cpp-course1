// 挑战题 8：shared_ptr 循环引用为何泄漏，weak_ptr 如何破局
#include <iostream>
#include <memory>
#include <string>
using namespace std;

struct Node {
    string name;
    shared_ptr<Node> next;   // 强引用
    weak_ptr<Node> weakNext; // 弱引用：不增加引用计数

    explicit Node(const string& n) : name(n) {}
    ~Node() {
        cout << "  析构节点 " << name << endl;
    }
};

int main() {
    cout << "=== 1. 两个 shared_ptr 互相引用 ===" << endl;
    {
        shared_ptr<Node> a = make_shared<Node>("A");
        shared_ptr<Node> b = make_shared<Node>("B");
        a->next = b;
        b->next = a;
        cout << "离开作用域前：a.use_count = " << a.use_count()
             << "，b.use_count = " << b.use_count() << endl;
    }
    cout << "离开作用域后：没有出现 A、B 的析构输出" << endl;
    cout << "原因：外部 shared_ptr 释放后，A、B 仍被对方强引用，计数各为 1，"
         << "永远到不了 0，形成内存泄漏" << endl;

    cout << "=== 2. 用 weak_ptr 打破循环 ===" << endl;
    {
        shared_ptr<Node> c = make_shared<Node>("C");
        shared_ptr<Node> d = make_shared<Node>("D");
        c->next = d;
        d->weakNext = c;  // 反向只建立弱引用
        cout << "离开作用域前：c.use_count = " << c.use_count()
             << "，d.use_count = " << d.use_count() << endl;
        cout << "d->weakNext 是否过期：" << (d->weakNext.expired() ? "是" : "否") << endl;
    }
    cout << "离开作用域后：C、D 正常析构，weak_ptr 不阻止对象销毁" << endl;
    return 0;
}
