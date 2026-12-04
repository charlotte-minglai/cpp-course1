#include <iostream>

// 例 8-2（按章节进度重建）：把 + 重载为友元/非成员函数，
// 这样左操作数可以是 double，编译器先把 double 隐式转换成 Complex。
class Complex {
private:
    double re_;
    double im_;

public:
    Complex(double re = 0.0, double im = 0.0) : re_(re), im_(im) {}

    friend Complex operator+(const Complex& a, const Complex& b);
    friend Complex operator-(const Complex& a, const Complex& b);
    friend std::ostream& operator<<(std::ostream& os, const Complex& c);
};

Complex operator+(const Complex& a, const Complex& b) {
    return Complex(a.re_ + b.re_, a.im_ + b.im_);
}

Complex operator-(const Complex& a, const Complex& b) {
    return Complex(a.re_ - b.re_, a.im_ - b.im_);
}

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
    Complex c1(1.0, 2.0);
    Complex c2(3.0, 4.0);

    std::cout << "c1 = " << c1 << '\n';
    std::cout << "c2 = " << c2 << '\n';
    std::cout << "c1 + c2 = " << c1 + c2 << '\n';
    std::cout << "c1 - c2 = " << c1 - c2 << '\n';
    std::cout << "2.5 + c1 = " << 2.5 + c1 << '\n';
    std::cout << "c1 + 2.5 = " << c1 + 2.5 << '\n';
    std::cout << "说明：非成员 operator+ 的两个操作数都可以做隐式转换，"
                 "所以 2.5 + c1 与 c1 + 2.5 都成立。\n";
    return 0;
}
