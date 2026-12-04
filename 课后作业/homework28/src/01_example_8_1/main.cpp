#include <iostream>

// 例 8-1（按章节进度重建）：用成员函数重载 + 和 -。
class Complex {
private:
    double re_;
    double im_;

public:
    Complex(double re = 0.0, double im = 0.0) : re_(re), im_(im) {}

    Complex operator+(const Complex& other) const {
        return Complex(re_ + other.re_, im_ + other.im_);
    }

    Complex operator-(const Complex& other) const {
        return Complex(re_ - other.re_, im_ - other.im_);
    }

    void print() const {
        std::cout << re_;
        if (im_ >= 0.0) {
            std::cout << "+" << im_ << "i";
        } else {
            std::cout << "-" << -im_ << "i";
        }
    }
};

int main() {
    Complex c1(1.0, 2.0);
    Complex c2(3.0, 4.0);

    std::cout << "c1 = "; c1.print(); std::cout << '\n';
    std::cout << "c2 = "; c2.print(); std::cout << '\n';

    std::cout << "c1 + c2 = "; (c1 + c2).print(); std::cout << '\n';
    std::cout << "c1 - c2 = "; (c1 - c2).print(); std::cout << '\n';

    // 构造函数不是 explicit，double 可以隐式转换成 Complex(2.5, 0)
    std::cout << "c1 + 2.5 = "; (c1 + 2.5).print(); std::cout << '\n';
    std::cout << "c1 - 0.5 = "; (c1 - 0.5).print(); std::cout << '\n';

    std::cout << "说明：2.5 + c1 不能编译，因为成员 operator+ 要求左操作数是 Complex。\n";
    return 0;
}
