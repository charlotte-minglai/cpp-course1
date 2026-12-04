// 常对象只能调用常成员函数；const 成员函数内不能修改普通数据成员
#include <iostream>
#include <string>

class Text {
private:
    std::string content;
public:
    explicit Text(const std::string& s) : content(s) {}

    // const 版本：常对象和普通对象都能调用
    const std::string& get() const {
        return content;
    }

    // 非 const 版本：只有普通对象能调用，可用于修改
    std::string& get() {
        return content;
    }
};

class Counter {
private:
    int value;
public:
    explicit Counter(int v) : value(v) {}
    int get() const { return value; }   // 常成员函数：只读
    void add(int d) { value += d; }     // 普通成员函数：可修改
};

int main() {
    const Text ct("常对象的内容");
    const std::string& constRef = ct.get();   // const 对象只能匹配 const 版
    std::cout << "const Text ct 调用 const 版 get()，内容 = " << constRef << "\n";

    Text t("普通对象的内容");
    t.get() = "改写后的内容";            // 非 const 版返回可写引用
    std::cout << "普通 Text t 调用非 const 版 get()，内容 = " << t.get() << "\n";

    const Counter c(10);
    std::cout << "const Counter c.get() = " << c.get() << "\n";
    // c.add(1);   // 编译错误：const 对象不能调用非 const 成员函数
    Counter normal(20);
    normal.add(5);
    std::cout << "普通 Counter add(5) 后 = " << normal.get() << "\n";
    return 0;
}
