#include <iostream>

// 通用版本：返回值较大的那个值的副本。
template <class T>
T myMax(const T& a, const T& b) {
    return a < b ? b : a;
}

// 指针重载版：比较指针所指向的值，返回指向较大者的指针。
// 这是“函数模板重载”，不是偏特化（函数模板不允许偏特化）。
template <class T>
T* myMax(T* a, T* b) {
    return *a < *b ? b : a;
}

int main() {
    std::cout << "进阶题 4：为 myMax 增加指针重载版\n\n";

    // 1. 值版本
    std::cout << "值版本 myMax(42, 99) = " << myMax(42, 99) << '\n';
    std::cout << "值版本 myMax(3.5, 2.5) = " << myMax(3.5, 2.5) << '\n';

    // 2. 指针重载版：比较 pointee，返回地址
    int x = 42;
    int y = 99;
    int* p = &x;
    int* q = &y;

    int* larger = myMax(p, q);
    std::cout << "\n指针版 myMax(p, q)：\n";
    std::cout << "  *p = " << *p << "，*q = " << *q << '\n';
    std::cout << "  返回指针指向的值 = " << *larger << '\n';
    std::cout << "  返回的是 &y 吗？" << (larger == &y ? "是" : "否") << '\n';
    std::cout << "  返回的是 &x 吗？" << (larger == &x ? "是" : "否") << '\n';

    // 3. 改变 x 的值，指针不变，重新比较
    x = 100;
    int* larger2 = myMax(p, q);
    std::cout << "\n把 x 改成 100 后再比较：\n";
    std::cout << "  *p = " << *p << "，*q = " << *q
              << "，返回指针指向 " << *larger2
              << "，是 &x 吗？" << (larger2 == &x ? "是" : "否") << '\n';

    // 4. double* 也能用同一个模板
    double d1 = 1.25;
    double d2 = 9.75;
    double* pd = myMax(&d1, &d2);
    std::cout << "\ndouble* 版本：*myMax(&d1, &d2) = " << *pd
              << "，是 &d2 吗？" << (pd == &d2 ? "是" : "否") << '\n';

    // 5. 数组元素同理
    int arr[] = {7, 1, 9, 4};
    int* pmax = myMax(&arr[1], &arr[3]);
    std::cout << "数组元素：myMax(&arr[1], &arr[3]) 指向 " << *pmax << '\n';

    std::cout << "\n说明：调用 myMax(p, q) 时，两个重载都可行，\n"
                 "但 T* 版本比通用 T 版本更特化，重载决议优先选中指针版，\n"
                 "所以返回的是指针（地址），比较的是 *p 和 *q，而不是地址大小。\n";
    return 0;
}
