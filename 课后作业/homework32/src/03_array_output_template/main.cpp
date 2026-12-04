// 例 9-1：数组输出函数模板，并扩展到 string 类型数组
#include <iostream>
#include <string>

using namespace std;

// 函数模板：T 由实参数组元素类型自动推导
template <typename T>
void outputArray(const T *array, int count) {
    for (int i = 0; i < count; ++i) {
        cout << array[i] << " ";
    }
    cout << endl;
}

int main() {
    const int a[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    const double b[6] = {1.1, 2.2, 3.3, 4.4, 5.5, 6.6};
    const char c[5] = {'H', 'e', 'l', 'l', 'o'};

    // 扩展：string 数组。只要能对 T 使用 cout <<，模板就能实例化
    const string words[4] = {"C++", "template", "STL", "string"};

    cout << "int 数组：";
    outputArray(a, 8);

    cout << "double 数组：";
    outputArray(b, 6);

    cout << "char 数组：";
    outputArray(c, 5);

    cout << "string 数组：";
    outputArray(words, 4);

    // string 用下标访问和输出都与内置类型一致，模板代码不需要任何改动
    cout << "string 数组第 2 个元素（下标 1） = " << words[1] << endl;
    cout << "words[1].size() = " << words[1].size() << endl;

    return 0;
}
