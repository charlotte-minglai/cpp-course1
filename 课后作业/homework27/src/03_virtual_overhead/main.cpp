#include <chrono>
#include <iomanip>
#include <iostream>

#if defined(__GNUC__)
#define NOINLINE __attribute__((noinline))
#else
#define NOINLINE
#endif

struct VirtualBase {
    int k_;
    VirtualBase() : k_(1) {}
    virtual ~VirtualBase() = default;
    NOINLINE virtual int f(int x) const { return x + k_; }
};

struct VirtualDerived : VirtualBase {
    NOINLINE int f(int x) const override { return x + k_ + 1; }
};

struct StaticBase {
    int k_;
    StaticBase() : k_(1) {}
    ~StaticBase() = default;
    NOINLINE int f(int x) const { return x + k_; }
};

struct StaticDerived : StaticBase {
    NOINLINE int f(int x) const { return x + k_ + 1; }
};

// 用 noinline 的运行函数隔离“调用分派”的成本；否则 -O2 可能把非虚调用直接内联掉。
NOINLINE long long runVirtual(VirtualBase* p, int n) {
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += p->f(i);  // 通过 vptr + 虚表槽位间接调用
    }
    return sum;
}

NOINLINE long long runStatic(StaticBase* p, int n) {
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        sum += p->f(i);  // 非虚函数：编译期确定目标
    }
    return sum;
}

int main() {
    const int N = 50000000;
    VirtualDerived vd;
    StaticDerived sd;
    VirtualBase* vp = &vd;
    StaticBase* sp = &sd;

    auto t0 = std::chrono::steady_clock::now();
    long long sumVirtual = runVirtual(vp, N);
    auto t1 = std::chrono::steady_clock::now();
    long long sumStatic = runStatic(sp, N);
    auto t2 = std::chrono::steady_clock::now();

    volatile long long sink = sumVirtual + sumStatic;
    (void)sink;

    double virtualMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
    double staticMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "调用次数 N = " << N << "\n";
    std::cout << "虚函数调用耗时：" << virtualMs << " ms，约 "
              << virtualMs * 1e6 / N << " ns/次\n";
    std::cout << "非虚调用耗时：  " << staticMs << " ms，约 "
              << staticMs * 1e6 / N << " ns/次\n";
    std::cout << "差值：          " << (virtualMs - staticMs) << " ms\n\n";

    std::cout << "对象大小（x86-64，MinGW g++ 8.1.0）：\n";
    std::cout << "sizeof(VirtualBase)    = " << sizeof(VirtualBase) << " 字节（含 vptr）\n";
    std::cout << "sizeof(VirtualDerived) = " << sizeof(VirtualDerived) << " 字节\n";
    std::cout << "sizeof(StaticBase)     = " << sizeof(StaticBase) << " 字节\n";
    std::cout << "sizeof(StaticDerived)  = " << sizeof(StaticDerived) << " 字节\n\n";
    std::cout << "说明：未开优化时两种调用都被函数调用开销主导，差距很小；"
                 "开 -O2 并用 noinline 隔离调用后，间接调用与直接调用的分派成本差异显现。\n";
    return 0;
}
