// Money 类：以“分”为内部单位，支持加、减、乘
#include <cmath>
#include <iomanip>
#include <iostream>

class Money {
public:
    Money() : cents_(0) {}
    Money(long long yuan, int fen) : cents_(yuan * 100 + fen) {}

    static Money fromCents(long long cents) {
        Money m;
        m.cents_ = cents;
        return m;
    }

    long long cents() const { return cents_; }

    Money operator+(const Money& rhs) const {
        return fromCents(cents_ + rhs.cents_);
    }

    Money operator-(const Money& rhs) const {
        return fromCents(cents_ - rhs.cents_);
    }

    Money operator*(long long factor) const {
        return fromCents(cents_ * factor);
    }

    // 小数倍单独命名，避免 int 实参在 long long 与 double 重载间产生二义性
    Money multiply(double factor) const {
        return fromCents(static_cast<long long>(std::llround(cents_ * factor)));
    }

    Money operator-() const {
        return fromCents(-cents_);
    }

    Money& operator+=(const Money& rhs) {
        cents_ += rhs.cents_;
        return *this;
    }

private:
    long long cents_;
};

std::ostream& operator<<(std::ostream& os, const Money& money) {
    long long value = money.cents();
    long long absolute = value < 0 ? -value : value;
    os << (value < 0 ? "-" : "") << absolute / 100 << "."
       << std::setw(2) << std::setfill('0') << absolute % 100
       << std::setfill(' ');
    return os;
}

int main() {
    Money a(12, 50);
    Money b(3, 75);
    Money c(5, 50);

    std::cout << "a = " << a << "，b = " << b << "，c = " << c << "\n";
    std::cout << "a + b = " << (a + b) << "\n";
    std::cout << "a - b = " << (a - b) << "\n";
    std::cout << "b - a = " << (b - a) << "\n";
    std::cout << "a * 3（整数倍）= " << (a * 3) << "\n";
    std::cout << "a.multiply(1.5)（小数倍，四舍五入到分）= " << a.multiply(1.5) << "\n";

    Money total = a;
    total += b;
    total += c;
    std::cout << "累加 a+b+c = " << total << "\n";
    std::cout << "内部以分为单位存储：a.cents() = " << a.cents() << "\n";
    std::cout << "用整数分避免浮点误差；乘以小数时明确做一次四舍五入。\n";
    return 0;
}
