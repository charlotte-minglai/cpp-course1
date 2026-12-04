#include <cstring>
#include <iostream>
#include <string>
#include <utility>

// 反例：只管理一块堆内存，但不写拷贝构造和拷贝赋值，
// 编译器生成的版本只复制指针（浅拷贝）。
class BadString {
private:
    char* data_;

public:
    explicit BadString(const char* s) : data_(new char[std::strlen(s) + 1]) {
        std::strcpy(data_, s);
    }

    ~BadString() { delete[] data_; }

    // 不声明拷贝构造/拷贝赋值：使用编译器生成的浅拷贝
    char* data() const { return data_; }
    char& operator[](std::size_t i) { return data_[i]; }
    const char* c_str() const { return data_; }
};

// 正例：三法则——析构、拷贝构造、拷贝赋值都自己写，进行深拷贝。
class FixedString {
private:
    char* data_;

public:
    explicit FixedString(const char* s = "") : data_(new char[std::strlen(s) + 1]) {
        std::strcpy(data_, s);
    }

    FixedString(const FixedString& other) : data_(new char[std::strlen(other.data_) + 1]) {
        std::strcpy(data_, other.data_);
    }

    FixedString& operator=(const FixedString& other) {
        if (this != &other) {
            FixedString tmp(other);   // 先复制，异常安全
            swap(tmp);                // 再交换，旧资源随 tmp 析构释放
        }
        return *this;
    }

    ~FixedString() { delete[] data_; }

    void swap(FixedString& other) noexcept {
        std::swap(data_, other.data_);
    }

    char* data() const { return data_; }
    char& operator[](std::size_t i) { return data_[i]; }
    const char* c_str() const { return data_; }
};

void crashDemo() {
    std::cout << "==== 浅拷贝导致的悬挂指针/双重释放 ====\n";
    BadString a("hello");
    BadString b("world");
    std::cout << "a = " << a.c_str() << "，b = " << b.c_str() << '\n';
    std::cout << "a 的缓冲区地址 = " << static_cast<const void*>(a.data()) << '\n';
    std::cout << "b 的缓冲区地址 = " << static_cast<const void*>(b.data()) << '\n';

    b = a;  // 浅拷贝：b.data_ 也指向 a 的缓冲区，b 原来的 "world" 泄漏
    std::cout << "\n执行 b = a 后：\n";
    std::cout << "a = " << a.c_str() << "，b = " << b.c_str() << '\n';
    std::cout << "a 的缓冲区地址 = " << static_cast<const void*>(a.data()) << '\n';
    std::cout << "b 的缓冲区地址 = " << static_cast<const void*>(b.data())
              << "（与 a 相同，说明只复制了指针）\n";

    b[0] = 'H';
    std::cout << "修改 b[0] 后：a = " << a.c_str() << "，b = " << b.c_str()
              << "（a 也被改成了 Hello）\n";
    std::cout << "作用域结束，a、b 依次析构，同一块内存被 delete[] 两次……" << std::endl;
    // 离开函数时 b、a 的析构函数各 delete[] 一次同一指针，堆被破坏
}

void fixedDemo() {
    std::cout << "==== 重载 operator= 后的深拷贝 ====\n";
    FixedString a("hello");
    FixedString b("world");
    std::cout << "a = " << a.c_str() << "，b = " << b.c_str() << '\n';
    std::cout << "a 的缓冲区地址 = " << static_cast<const void*>(a.data()) << '\n';
    std::cout << "b 的缓冲区地址 = " << static_cast<const void*>(b.data()) << '\n';

    b = a;  // 深拷贝：b 得到自己的新缓冲区
    std::cout << "\n执行 b = a 后：\n";
    std::cout << "a 的缓冲区地址 = " << static_cast<const void*>(a.data()) << '\n';
    std::cout << "b 的缓冲区地址 = " << static_cast<const void*>(b.data())
              << "（与 a 不同，说明复制了内容）\n";

    b[0] = 'H';
    std::cout << "修改 b[0] 后：a = " << a.c_str() << "，b = " << b.c_str()
              << "（互不影响）\n";

    {
        FixedString c("self");
        c = c;  // 自赋值：先复制再交换，仍然安全
        std::cout << "自赋值 c = c 后：c = " << c.c_str() << '\n';
    }
    std::cout << "析构正常，程序退出码 0。\n";
}

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "crash") {
        crashDemo();
        return 0;
    }
    fixedDemo();
    return 0;
}
