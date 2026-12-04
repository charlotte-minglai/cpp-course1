// 挑战题 ⑤：给 Store 增加 isEmpty() 查询函数，用异常替代硬 exit(1)。
// 调用方可以先查询，也可以在误用时捕获 std::runtime_error，程序仍可继续运行。
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

template <typename T>
class Store {
public:
    Store() : item(), haveValue(false) {}

    bool isEmpty() const { return !haveValue; }

    const T &getElem() const {
        if (isEmpty()) {
            throw runtime_error("Store 为空：请先 putElem() 再取元素");
        }
        return item;
    }

    void putElem(const T &x) {
        item = x;
        haveValue = true;
    }

private:
    T item;
    bool haveValue;
};

int main() {
    cout << boolalpha;

    Store<int> a;
    cout << "a.isEmpty() = " << a.isEmpty() << endl;

    try {
        cout << a.getElem() << endl;  // 空仓库，抛异常
    } catch (const exception &e) {
        cout << "捕获异常：" << e.what() << endl;
    }

    a.putElem(42);
    cout << "放入 42 后：a.isEmpty() = " << a.isEmpty()
         << "，a.getElem() = " << a.getElem() << endl;

    Store<string> text;
    if (text.isEmpty()) {
        cout << "字符串仓库为空，先放入元素。" << endl;
    }
    text.putElem("hello template");
    cout << "text.isEmpty() = " << text.isEmpty()
         << "，text.getElem() = " << text.getElem() << endl;

    cout << "程序正常执行到最后，没有 exit(1)。" << endl;
    return 0;
}
