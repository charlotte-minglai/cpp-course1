// L3「让 AI 写 benchmark」——手写版本
// 特点：不抽象计时框架，三种写法各写一个函数，代码直白、易核对。
#include <chrono>
#include <iomanip>
#include <iostream>

const long long N = 50000000LL;
const int REPEAT = 3;

#if defined(_MSC_VER)
#define NOINLINE __declspec(noinline)
#else
#define NOINLINE __attribute__((noinline))
#endif

NOINLINE long long step_call(long long x, long long seed) {
    return x * 2 + seed;
}

inline long long step_inline(long long x, long long seed) {
    return x * 2 + seed;
}

#define STEP_MACRO(x, seed) ((x) * 2 + (seed))

volatile long long sink = 0;

long long sum_call(long long seed) {
    long long s = 0;
    for (long long i = 1; i <= N; ++i) s += step_call(i, seed);
    return s;
}

long long sum_inline(long long seed) {
    long long s = 0;
    for (long long i = 1; i <= N; ++i) s += step_inline(i, seed);
    return s;
}

long long sum_macro(long long seed) {
    long long s = 0;
    for (long long i = 1; i <= N; ++i) s += STEP_MACRO(i, seed);
    return s;
}

double measure(long long (*fn)(long long), long long seed, long long& checksum) {
    double best = 1e100;
    for (int r = 0; r < REPEAT; ++r) {
        auto t0 = std::chrono::steady_clock::now();
        checksum = fn(seed);
        auto t1 = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        if (ms < best) best = ms;
    }
    sink = checksum;
    return best;
}

int main() {
    volatile long long seed_src = 12345;
    const long long seed = seed_src;

    long long c1 = 0, c2 = 0, c3 = 0;
    double t1 = measure(sum_call, seed, c1);
    double t2 = measure(sum_inline, seed, c2);
    double t3 = measure(sum_macro, seed, c3);

    std::cout << "N = " << N << ", best of " << REPEAT << " runs\n";
    std::cout << "function call : " << std::fixed << std::setprecision(2)
              << t1 << " ms, checksum = " << c1 << '\n';
    std::cout << "inline        : " << std::fixed << std::setprecision(2)
              << t2 << " ms, checksum = " << c2 << '\n';
    std::cout << "macro         : " << std::fixed << std::setprecision(2)
              << t3 << " ms, checksum = " << c3 << '\n';
    std::cout << "all checksums equal: "
              << (c1 == c2 && c2 == c3 ? "yes" : "no") << '\n';
    return 0;
}
