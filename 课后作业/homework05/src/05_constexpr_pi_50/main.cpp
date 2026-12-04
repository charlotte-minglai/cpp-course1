// 挑战题 1：用 constexpr 在编译期把 pi 算到小数点后 50 位
// 做法：定点十进制大整数 + Machin 公式 pi = 16*atan(1/5) - 4*atan(1/239)。
// 每个 int 存一位十进制数字，下标 0 是最低位，共 64 位，小数点定在第 63 位之后，
// 即数值 = 整数 / 10^63。atan 用交错级数展开。
#include <iostream>

constexpr int DIGITS = 64;   // 64 个十进制位
constexpr int SCALE = 63;    // 小数点位置：value = 整数 / 10^63

struct Dec {
    int d[DIGITS];
};

constexpr Dec make_zero() {
    Dec r{};
    for (int i = 0; i < DIGITS; ++i) {
        r.d[i] = 0;
    }
    return r;
}

// 返回 10^pos
constexpr Dec power_of_ten(int pos) {
    Dec r = make_zero();
    if (pos >= 0 && pos < DIGITS) {
        r.d[pos] = 1;
    }
    return r;
}

constexpr bool is_zero(const Dec& a) {
    for (int i = 0; i < DIGITS; ++i) {
        if (a.d[i] != 0) {
            return false;
        }
    }
    return true;
}

// 大整数除以小整数（m < 100000），返回商，余数丢弃（级数项够长，误差在末位）
constexpr Dec div_small(Dec a, int m) {
    long long rem = 0;
    for (int i = DIGITS - 1; i >= 0; --i) {
        long long cur = rem * 10 + a.d[i];
        a.d[i] = static_cast<int>(cur / m);
        rem = cur % m;
    }
    return a;
}

// 大整数乘以小整数，进位逐位传播
constexpr Dec mul_small(Dec a, int m) {
    long long carry = 0;
    for (int i = 0; i < DIGITS; ++i) {
        long long cur = static_cast<long long>(a.d[i]) * m + carry;
        a.d[i] = static_cast<int>(cur % 10);
        carry = cur / 10;
    }
    return a;  // 本题量级不会产生第 65 位，溢出位直接舍弃
}

constexpr Dec add(const Dec& a, const Dec& b) {
    Dec r = make_zero();
    int carry = 0;
    for (int i = 0; i < DIGITS; ++i) {
        int cur = a.d[i] + b.d[i] + carry;
        r.d[i] = cur % 10;
        carry = cur / 10;
    }
    return r;
}

// 要求 a >= b
constexpr Dec sub(const Dec& a, const Dec& b) {
    Dec r = a;
    int borrow = 0;
    for (int i = 0; i < DIGITS; ++i) {
        int cur = r.d[i] - b.d[i] - borrow;
        if (cur < 0) {
            cur += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        r.d[i] = cur;
    }
    return r;
}

// 计算 atan(1/x) * 10^63，x >= 2
// atan(1/x) = 1/x - 1/(3x^3) + 1/(5x^5) - ...
constexpr Dec atan_inv(int x) {
    const int x_squared = x * x;
    Dec term = div_small(power_of_ten(SCALE), x);
    Dec sum = term;
    bool minus = true;
    for (int k = 1; k < 200; ++k) {
        term = div_small(term, x_squared);
        if (is_zero(term)) {
            break;
        }
        Dec part = div_small(term, 2 * k + 1);
        if (is_zero(part)) {
            break;
        }
        sum = minus ? sub(sum, part) : add(sum, part);
        minus = !minus;
    }
    return sum;
}

// Machin 公式：pi = 16*atan(1/5) - 4*atan(1/239)
constexpr Dec compute_pi() {
    Dec a = atan_inv(5);
    Dec b = atan_inv(239);
    Dec left = mul_small(a, 16);
    Dec right = mul_small(b, 4);
    return sub(left, right);
}

constexpr Dec PI = compute_pi();

// 编译期校验前几位，算错则编译失败
static_assert(PI.d[63] == 3, "整数部分应为 3");
static_assert(PI.d[62] == 1 && PI.d[61] == 4 && PI.d[60] == 1, "小数前三位应为 141");
static_assert(PI.d[59] == 5 && PI.d[58] == 9 && PI.d[57] == 2, "第 4~6 位应为 592");
static_assert(PI.d[13] == 0, "第 50 位小数应为 0（3.14159265358979323846264338327950288419716939937510）");

int main() {
    std::cout << "编译期计算的 pi（小数点后 50 位）：\n";
    std::cout << PI.d[63] << '.';
    for (int i = SCALE - 1; i >= SCALE - 50; --i) {
        std::cout << PI.d[i];
    }
    std::cout << "\n";

    // 顺便多输出几位，便于核对
    std::cout << "多给 10 位：";
    for (int i = SCALE - 51; i >= SCALE - 60; --i) {
        std::cout << PI.d[i];
    }
    std::cout << "\n";
    return 0;
}
