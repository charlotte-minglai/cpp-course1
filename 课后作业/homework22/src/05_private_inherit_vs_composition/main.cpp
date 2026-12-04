// 挑战题 ⑥：私有继承与组合实现 has-a 的对比
// 两种方式都实现“栈建立在 vector 之上”，对外接口相同。
#include <iostream>
#include <vector>

using namespace std;

// 方式 A：私有继承。StackA is-implemented-in-terms-of vector<int>
class StackA : private vector<int> {
public:
    void push(int x) { push_back(x); }
    int pop() {
        int x = back();
        pop_back();
        return x;
    }
    bool empty() const { return vector<int>::empty(); }  // 必须限定，否则递归
    size_t size() const { return vector<int>::size(); }
};

// 方式 B：组合。StackB has-a vector<int>
class StackB {
public:
    void push(int x) { data.push_back(x); }
    int pop() {
        int x = data.back();
        data.pop_back();
        return x;
    }
    bool empty() const { return data.empty(); }
    size_t size() const { return data.size(); }

private:
    vector<int> data;
};

template <typename Stack>
void exercise(const char *name) {
    Stack s;
    for (int i = 1; i <= 5; ++i) {
        s.push(i * 10);
    }
    cout << name << ": size=" << s.size() << ", pop order:";
    while (!s.empty()) {
        cout << " " << s.pop();
    }
    cout << endl;
}

int main() {
    exercise<StackA>("private inheritance");
    exercise<StackB>("composition      ");

    cout << "\nsizeof(StackA)=" << sizeof(StackA)
         << ", sizeof(StackB)=" << sizeof(StackB)
         << ", sizeof(vector<int>)=" << sizeof(vector<int>) << endl;

    // 私有继承的对象不能当作 vector 使用：
    // vector<int> *p = new StackA;   // 错误：私有继承，类外不可转换
    // 组合则根本没有这层关系，封装更彻底。
    cout << "\nBoth expose only push/pop/empty/size; vector's interface is hidden."
         << endl;
    return 0;
}
