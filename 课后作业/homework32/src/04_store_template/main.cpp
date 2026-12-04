// 例 9-2：类模板 Store，观察空仓库调用 getElem() 的“熔断”输出。
// getElem() 在 haveValue 为 false 时打印提示并调用 exit(1) 直接终止进程，
// 因此它后面的语句不会执行——这就是题目所说的“熔断”。
#include <cstdlib>
#include <iostream>

using namespace std;

template <class T>
class Store {
public:
    Store() : item(), haveValue(false) {}

    T &getElem();                    // 取元素，空仓库时熔断
    void putElem(const T &x);        // 存入元素

private:
    T item;
    bool haveValue;
};

template <class T>
T &Store<T>::getElem() {
    if (!haveValue) {
        cout << "No item present!" << endl;
        exit(1);  // 硬终止：整个进程立即结束
    }
    return item;
}

template <class T>
void Store<T>::putElem(const T &x) {
    item = x;
    haveValue = true;
}

int main() {
    Store<int> s;
    s.putElem(3);
    cout << "s.getElem() = " << s.getElem() << endl;

    Store<double> d;
    cout << "准备读取空仓库 d：" << endl;
    const double value = d.getElem();  // 熔断：打印提示后 exit(1)，不会返回
    cout << "d.getElem() = " << value << endl;  // 不会执行

    cout << "这一行永远不会执行。" << endl;
    return 0;
}
