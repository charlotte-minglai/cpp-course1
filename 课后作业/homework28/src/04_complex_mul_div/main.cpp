#include <iostream>
#include <stdexcept>

// 在第 3 题 Complex 的基础上，为 * 和 / 增加友元重载。
class Complex {
private:
    double re_;
    double im_;

public:
    Complex(double re = 0.0, double im = 0.0) : re_(re), im_(im) {}

    Complex& operator+=(const Complex& other) {
        re_ += other.re_;
        im_ += other.im_;
        return *this;
    }

    Complex& operator++() {
        ++re_;
        return *this;
    }

    Complex operator++(int) {
        Complex old(*this);
        ++re_;
        return old;
    }

    bool operator==(const Complex& other) const {
        return re_ == other.re_ && im_ == other.im_;
    }

    friend Complex operator*(const Complex& a, const Complex& b);
    friend Complex operator/(const Complex& a, const Complex& b);
    friend std::ostream& operator<<(std::ostream& os, const Complex& c);
};

Complex operator*(const Complex& a, const Complex& b) {
    return Complex(a.re_ * b.re_ - a.im_ * b.im_,
                   a.re_ * b.im_ + a.im_ * b.re_);
}

Complex operator/(const Complex& a, const Complex& b) {
    double denominator = b.re_ * b.re_ + b.im_ * b.im_;
    if (denominator == 0.0) {
        throw std::runtime_error("复数除法：除数为零");
    }
    return Complex((a.re_ * b.re_ + a.im_ * b.im_) / denominator,
                   (a.im_ * b.re_ - a.re_ * b.im_) / denominator);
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

    std::cout << "c1 = " << c1 << "，c2 = " << c2 << '\n';
    std::cout << "c1 * c2 = " << c1 * c2 << '\n';
    std::cout << "c1 / c2 = " << c1 / c2 << '\n';
    std::cout << "2 * c1 = " << 2.0 * c1 << '\n';
    std::cout << "c1 * 2 = " << c1 * 2.0 << '\n';
    std::cout << "c1 / 2 = " << c1 / 2.0 << '\n';
    std::cout << "(c1 * c2) / c2 = " << (c1 * c2) / c2 << '\n';

    try {
        Complex zero(0.0, 0.0);
        Complex result = c1 / zero;
        std::cout << "c1 / 0 = " << result << '\n';
    } catch (const std::runtime_error& e) {
        std::cout << "c1 / 0 抛出异常，捕获：" << e.what() << '\n';
    }
    return 0;
}
