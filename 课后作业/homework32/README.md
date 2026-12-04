# 第 32 次课后作业：函数模板与类模板

> 题目见 [题目.png](题目.png)。

## 基础题（必做）

### 1. 函数模板 abs 的完整定义

**题目**：写出函数模板 `abs` 的完整定义。

**答案**：

```cpp
template <typename T>
T abs(T x) {
    return x < 0 ? -x : x;
}
```

说明：

- `template <typename T>` 声明一个类型参数 `T`；`typename` 也可以写成 `class`，二者在模板类型参数处等价。
- 调用 `abs(-3)` 时，编译器由实参 `-3` 推导出 `T = int`，隐式实例化出 `int abs(int)`；`abs(-3.5)` 实例化出 `double abs(double)`。也可以显式指定：`abs<double>(-3)`。
- 该定义要求 `T` 支持 `x < 0` 比较和一元 `-x` 取负。对 `int`、`double`、`long long` 等有符号算术类型成立；对 `unsigned` 类型，`x < 0` 永远为假，`-x` 会按无符号回绕，结果不正确；对 `std::string` 等没有 `< 0` 和一元负号的类型则无法实例化（编译错误）。
- 标准库也提供了 `std::abs` 以及 C 风格的 `::abs`；如果同时 `using namespace std;`，直接写 `abs(-3)` 可能选中标准库的重载而不是这个模板。为避免混淆，可以把它放进自己的命名空间：

```cpp
namespace mylib {
template <typename T>
T abs(T x) { return x < 0 ? -x : x; }
}
// mylib::abs(-5)
```

- 更通用的写法可以加返回类型推导或约束（C++20 `requires std::is_signed_v<T>`），但本题按基础函数模板给出上面的经典形式。

### 2. 类模板成员函数类外定义的语法形式

**题目**：说明类模板成员函数类外定义的语法形式。

**答案**：每个类外定义的成员函数都要**单独**写模板头，并在类名后带上模板参数：

```cpp
template <typename T>
class Store {
public:
    T &getElem();
    void putElem(const T &x);
private:
    T item;
    bool haveValue;
};

// 类外定义：template 头 + 类名<T>::
template <typename T>
T &Store<T>::getElem() {
    if (!haveValue) { /* ... */ }
    return item;
}

template <typename T>
void Store<T>::putElem(const T &x) {
    item = x;
    haveValue = true;
}
```

规则与注意点：

1. **每个函数都要有自己的 `template <...>` 头**，不能只在第一个函数前写一次。
2. **作用域要写成 `Store<T>::`**，不能只写 `Store::`；`T` 是该函数的模板参数，名字可以与类模板的参数名不同（按位置对应），但通常保持一致。
3. 类模板的成员函数**定义必须对实例化点可见**，所以通常直接写在头文件里（或与使用它的代码放在同一个翻译单元）。如果只把定义放在另一个 `.cpp` 里，其他翻译单元实例化时会找不到定义，产生链接错误（undefined reference）。
4. 静态数据成员的类外定义：

```cpp
template <typename T>
int Store<T>::count = 0;   // 类内声明 static int count;
```

5. 如果成员函数本身还是函数模板（类模板 + 成员函数模板），需要两层模板头：

```cpp
template <typename T>
template <typename U>
void Store<T>::assign(const U &x) { item = static_cast<T>(x); }
```

6. 类模板的默认模板实参只在类声明处写一次，类外定义时不重复。
7. 嵌套类型、友元函数的类外定义也要带上外围类模板的 `template` 头和 `Store<T>::` 限定。

## 进阶题（熟练）

### 3. 上机完成例 9-1，再扩展 string 类型数组的输出

**题目**：上机完成例 9-1（数组输出函数模板），再扩展 `string` 类型数组的输出。

**答案**：例 9-1 的 `outputArray` 是一个典型的函数模板：

```cpp
template <typename T>
void outputArray(const T *array, int count) {
    for (int i = 0; i < count; ++i) {
        cout << array[i] << " ";
    }
    cout << endl;
}
```

`T` 由传入的数组指针自动推导：传 `const int*` 得 `T = int`，传 `const double*` 得 `T = double`。模板对元素类型只有一个要求：能用 `cout <<` 输出。`std::string` 重载了 `operator<<`，所以把 `const string words[4]` 传进去，编译器实例化出 `outputArray<string>`，不需要修改模板本体，这就是泛型编程的复用价值。

`char` 数组的例子输出的是字符本身（`H e l l o`），不是字符串整体；如果传的是以 `'\0'` 结尾的 C 字符串，模板仍按 `char` 逐个输出，需要自己保证 `count` 不含结尾的 `'\0'` 或另行处理。

**运行结果**（`src/03_array_output_template`）：

```text
int 数组：1 2 3 4 5 6 7 8 
double 数组：1.1 2.2 3.3 4.4 5.5 6.6 
char 数组：H e l l o 
string 数组：C++ template STL string 
string 数组第 2 个元素（下标 1） = template
words[1].size() = 8
```

说明：`words[1]` 是 `"template"`，长度为 8；`string` 数组和内置类型数组使用同一个模板，验证了模板的通用性。

### 4. 上机完成例 9-2，观察 d.getElem() 的熔断输出

**题目**：上机完成例 9-2（类模板 `Store`），观察 `d.getElem()` 的“熔断”输出。

**答案**：例 9-2 的 `Store<T>` 用一个 `bool haveValue` 记录仓库里是否有元素；`getElem()` 在空仓库时打印 `No item present!` 并调用 `exit(1)`：

```cpp
template <class T>
T &Store<T>::getElem() {
    if (!haveValue) {
        cout << "No item present!" << endl;
        exit(1);          // 硬终止整个进程
    }
    return item;
}
```

主函数先给 `Store<int> s` 放入 3 并正常取出，然后定义空的 `Store<double> d`，调用 `d.getElem()`。`exit(1)` 会立即终止进程，因此：

- `No item present!` 之后的“d.getElem() = ...”以及最后的提示语句都不会执行；
- 进程退出码为 1；
- `exit` 会刷新并关闭标准流，所以提示语仍能显示；但它**不会**对自动对象做栈展开，局部对象的析构函数不会执行（这一点与异常不同）；
- `Store<int>` 和 `Store<double>` 是同一个类模板的两个独立实例化，成员和 `haveValue` 状态互不影响。

**运行结果**（`src/04_store_template`，实际退出码 1）：

```text
s.getElem() = 3
准备读取空仓库 d：
No item present!
```

在 shell 中运行后 `echo $?` 得到 `1`，说明进程被 `exit(1)` 终止；`d.getElem() = ...` 和后面的“这一行永远不会执行”都没有输出，这就是“熔断”效果。

## 挑战题（拓展）

### 5. 给 Store 加上 isEmpty() 查询函数，替代硬 exit(1)

**题目**：给 `Store` 增加 `isEmpty()` 查询函数，用更合理的方式替代硬编码的 `exit(1)`。

**答案**：把“仓库是否为空”变成可查询的状态，并让 `getElem()` 在误用时抛出异常，而不是直接杀死进程：

```cpp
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
    void putElem(const T &x) { item = x; haveValue = true; }

private:
    T item;
    bool haveValue;
};
```

改进点：

1. **查询与取值分离**：`isEmpty()` 是 `const` 查询函数，不改变状态；调用方可以在正常流程中先判断，再决定是否取值，避免用异常做普通控制流。
2. **异常替代熔断**：`getElem()` 在空仓库时抛出 `std::runtime_error`，调用方用 `try/catch` 捕获后可以打印提示并继续执行；程序不会被迫终止，也不会像 `exit(1)` 那样跳过栈展开、导致局部对象析构不执行。
3. **可测试、可复用**：库代码不应擅自 `exit`，否则使用该模板的程序无法决定错误处理策略；抛出异常把决定权交给调用方。
4. **接口一致性**：`getElem()` 改为 `const` 成员，返回 `const T&`，空仓库时抛异常；`isEmpty()` 与 `putElem()` 的语义清晰。

**运行结果**（`src/05_store_isempty`）：

```text
a.isEmpty() = true
捕获异常：Store 为空：请先 putElem() 再取元素
放入 42 后：a.isEmpty() = false，a.getElem() = 42
字符串仓库为空，先放入元素。
text.isEmpty() = false，text.getElem() = hello template
程序正常执行到最后，没有 exit(1)。
```

可以看到：第一次取空仓库被 `catch` 捕获后程序继续运行；放入 42 后正常取值；`Store<string>` 也同样工作，最后程序正常返回。对比例 9-2，`exit(1)` 会让进程直接结束，而异常版本把错误处理的控制权还给了调用方。

### 6. 思考：模板是编译期机制还是运行期机制？实例化发生在何时？

**题目**：思考模板是编译期机制还是运行期机制？实例化发生在何时？

**答案**：

（1）**模板是编译期机制**。模板本身不是可执行代码，也不是运行期对象，而是一份“代码模式/蓝图”。编译器在看到具体用法时，用实参类型替换模板参数，生成真正的函数或类，这个过程叫**实例化（instantiation）**。类型检查、名字查找、代码生成都在编译期完成；运行期的二进制里只有实例化后的具体函数和类，不存在“模板”这一层，也没有类似虚函数表的运行期分派开销（模板与虚函数是两种不同的多态机制：前者编译期静态多态，后者运行期动态多态）。

（2）**实例化时机**：

- **隐式实例化**：当代码第一次需要该特化的完整定义时，由编译器在使用点自动生成。例如调用 `abs(-3)`、定义 `Store<int> s;`、对函数模板取地址、`sizeof(Store<int>)` 等。函数模板通常在使用点实例化；类模板在需要完整类型时实例化其成员。
- **显式实例化**：程序员用语法强制在某一点生成，例如

```cpp
template class Store<int>;              // 显式实例化整个类
template double abs<double>(double);    // 显式实例化函数模板
```

  这样可以控制生成位置、减少多个翻译单元的重复实例化，或把模板定义藏在 `.cpp` 中（配合显式实例化声明 `extern template`）。
- **显式特化**：为某个具体类型提供专门实现，例如 `template <> class Store<bool> { /* 针对 bool 的专用实现 */ };`。它在编译期被选中，优先级高于主模板；显式特化本身也是编译期行为。
- **两阶段查找**：模板定义时检查不依赖模板参数的名字；实例化时再检查依赖模板参数的名字（ADL 也在这个阶段参与）。因此模板的定义通常要放在头文件中，保证实例化点能看到完整定义。

（3）**链接与开销**：同一个特化可能在多个翻译单元中被隐式实例化，链接器会把它们合并（通常通过 weak/COMDAT 符号，遵守 ODR）。代价是编译时间变长、代码体积可能膨胀（每个类型一份实例）；收益是运行期没有额外分派开销，且类型安全由编译器保证。模板元编程（如 `std::integral_constant`、`if constexpr`）也是在编译期完成计算，不会留下运行期循环。

（4）**与运行期机制的区别**：虚函数的多态在运行期通过 `vptr`/`vtable` 决定调用哪个函数；模板的多态在编译期由具体类型决定生成哪份代码。前者适合“运行时才知道对象类型”的场景，后者适合“编译期已知类型、追求零开销”的场景。二者可以结合（类模板的成员函数可以是虚函数），但模板本身不是运行期机制。

## 程序清单

| 目录 | 对应题目 | 说明 |
| --- | --- | --- |
| `src/03_array_output_template` | 进阶题 3 | 例 9-1 数组输出函数模板，扩展 `string` 数组 |
| `src/04_store_template` | 进阶题 4 | 例 9-2 类模板 `Store`，观察空仓库 `exit(1)` 熔断 |
| `src/05_store_isempty` | 挑战题 5 | 增加 `isEmpty()`，用 `runtime_error` 替代硬 `exit(1)` |

## 编译与运行说明

每个目录独立编译：

```bash
cd src/03_array_output_template
g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
./app.exe
```

本机为 MinGW-w64 GCC 8.1.0，只支持到 C++17；本次作业未使用 C++20 特性（如 concepts、`std::span`），上面的写法均可在 C++17 下编译。源码按 UTF-8 保存，`-fexec-charset=GBK` 用于 Windows 控制台中文显示；README 中的输出为实际运行结果（GBK 输出转 UTF-8 记录）。`src/04_store_template` 的退出码为 1，属预期“熔断”行为。
