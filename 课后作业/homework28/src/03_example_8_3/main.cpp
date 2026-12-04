#include <iostream>

// 例 8-3（按章节进度重建）：复合赋值 +=、前置/后置 ++、相等比较 == 和输出 <<。
class Complex {
private:
    double re_;
    double im_;

public:
    Complex(double re = 0.0, double im = 0.0) : re_(re), im_(im) {}

    Complex& operator+=(const Complex& other) {
        re_ += other.re_;
        im_ += other.im_;
        return *this;               // 复合赋值返回自身引用，支持 a += b += c
    }

    Complex& operator++() {         // 前置 ++：先加，返回引用
        ++re_;
        return *this;
    }

    Complex operator++(int) {       // 后置 ++：哑元 int，返回旧值的副本
        Complex old(*this);
        ++re_;
        return old;
    }

    bool operator==(const Complex& other) const {
        return re_ == other.re_ && im_ == other.im_;
    }

    friend std::ostream& operator<<(std::ostream& os, const Complex& c);
};

std::ostream& operator<<(std::ostream& os, const Complex& c) {
    os << c.re_;
    if (c.im_ >= 0.0) {
        os << "+" << c.im_ << "i";
    } else {
        os << "-" << -c.im_ << "i";
    }
    return os;
}

int main() {
    Complex c(1.0, 2.0);
    std::cout << "初始 c = " << c << '\n';

    Complex d = ++c;
    std::cout << "d = ++c 后：d = " << d << "，c = " << c << '\n';

    Complex e = c++;
    std::cout << "e = c++ 后：e = " << e << "，c = " << c << '\n';

    c += Complex(4.0, -1.0);
    std::cout << "c += (4-1i) 后：c = " << c << '\n';

    std::cout << "c == Complex(7,1) ? " << (c == Complex(7.0, 1.0) ? "true" : "false") << '\n';
    std::cout << "c == Complex(7,2) ? " << (c == Complex(7.0, 2.0) ? "true" : "false") << '\n';
    return 0;
}
