// L2 性能测：循环 1 亿次求和，对比 函数调用 / inline / 宏 / constexpr
// 编译：
//   g++ -std=c++17 -Wall -Wextra -fexec-charset=GBK *.cpp -o app.exe
//   g++ -std=c++17 -O2 -Wall -Wextra -fexec-charset=GBK *.cpp -o app_O2.exe
#include <iostream>
#include <iomanip>
#include <chrono>

constexpr long long N = 100000000LL;

#if defined(_MSC_VER)
#define NOINLINE __declspec(noinline)
#else
#define NOINLINE __attribute__((noinline))
#endif

// 强制不内联，代表“真实函数调用”的基线
NOINLINE long long step_func(long long x, long long seed) {
    return x * 2 + seed;
}

// 普通 inline 函数：是否展开由编译器决定
inline long long step_inline(long long x, long long seed) {
    return x * 2 + seed;
}

// 编译期可求值的版本
constexpr long long step_constexpr(long long x, long long seed) {
    return x * 2 + seed;
}

// 宏版本：预处理阶段直接文本替换
#define STEP_MACRO(x, seed) ((x) * 2 + (seed))

volatile long long g_sink = 0;

#define RUN_CASE(NAME, EXPR)                                                   \
    do {                                                                       \
        double best_ms = 1e100;                                                \
        long long checksum = 0;                                                \
        for (int r = 0; r < 3; ++r) {                                          \
            auto t0 = std::chrono::steady_clock::now();                        \
            long long sum = 0;                                                 \
            for (long long i = 1; i <= N; ++i) sum += (EXPR);                  \
            auto t1 = std::chrono::steady_clock::now();                        \
            checksum = sum;                                                    \
            double ms = std::chrono::duration<double, std::milli>(t1 - t0)     \
                            .count();                                          \
            if (ms < best_ms) best_ms = ms;                                    \
        }                                                                      \
        g_sink = checksum;                                                     \
        std::cout << std::left << std::setw(16) << NAME << std::right          \
                  << std::fixed << std::setprecision(2) << std::setw(10)       \
                  << best_ms << " ms  checksum=" << checksum << '\n';          \
    } while (0)

int main() {
    // 用 volatile 读入种子，避免编译器把整个求和折叠成常量
    volatile long long seed_src = 12345;
    const long long seed = seed_src;

    std::cout << "N = " << N << ", seed = " << seed << ", best of 3 runs\n";
    std::cout << "---------------------------------------------------------\n";
    RUN_CASE("function call", step_func(i, seed));
    RUN_CASE("inline", step_inline(i, seed));
    RUN_CASE("macro", STEP_MACRO(i, seed));
    RUN_CASE("constexpr", step_constexpr(i, seed));
    std::cout << "---------------------------------------------------------\n";
    std::cout << "sink = " << g_sink << '\n';
    return 0;
}
