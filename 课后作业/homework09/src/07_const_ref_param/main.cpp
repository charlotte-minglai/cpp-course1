// const T& 形参：不拷贝实参、不修改实参、能绑定临时对象
#include <iostream>
#include <string>

struct Big {
    int data[256];
    static int copies;

    Big() {
        for (int& v : data) v = 1;
    }
    Big(const Big& other) {
        ++copies;
        for (int i = 0; i < 256; ++i) data[i] = other.data[i];
    }
};
int Big::copies = 0;

int byValue(Big b) {                 // 按值：发生一次拷贝
    return b.data[0];
}

int byConstRef(const Big& b) {       // const 引用：不拷贝，也不能改
    return b.data[0];
}

int byNonConstRef(Big& b) {          // 非 const 引用：不拷贝，可修改实参
    b.data[0] = 7;
    return b.data[0];
}

void showText(const std::string& s) {  // const 引用可绑定 const char* 生成的临时 string
    std::cout << "  showText 收到：" << s << "\n";
}

int main() {
    Big x;

    Big::copies = 0;
    std::cout << "byValue(x)       = " << byValue(x)
              << "，拷贝次数 = " << Big::copies << "\n";

    Big::copies = 0;
    std::cout << "byConstRef(x)    = " << byConstRef(x)
              << "，拷贝次数 = " << Big::copies << "\n";

    Big::copies = 0;
    std::cout << "byNonConstRef(x) = " << byNonConstRef(x)
              << "，拷贝次数 = " << Big::copies << "，x.data[0] 已被改为 " << x.data[0] << "\n";

    const Big cx;
    std::cout << "const 对象也能传给 const 引用：" << byConstRef(cx) << "\n";
    // byNonConstRef(cx);   // 编译错误：const 对象不能绑定到非 const 引用

    std::cout << "const 引用绑定临时对象：\n";
    showText("临时字符串");

    std::cout << "sizeof(Big) = " << sizeof(Big) << " 字节，按值传递每次都要复制这么多字节。\n";
    return 0;
}
