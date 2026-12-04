// 热点分析演示：hot() 占绝大部分时间，cold() 只占很小一部分。
// 本机没有 Linux perf / Intel VTune，改用 MinGW 自带的 gprof：
//   g++ -std=c++17 -O2 -pg main.cpp -o app_pg.exe
//   ./app_pg.exe
//   gprof app_pg.exe gmon.out
#include <iostream>

#if defined(_MSC_VER)
#define NOINLINE __declspec(noinline)
#else
#define NOINLINE __attribute__((noinline))
#endif

volatile long long g_sink = 0;

NOINLINE long long hot(long long n) {
    long long s = 0;
    for (long long i = 0; i < n; ++i) {
        s += i * 2 + 1;
    }
    return s;
}

NOINLINE long long cold(long long n) {
    long long s = 0;
    for (long long i = 0; i < n; ++i) {
        s += i;
    }
    return s;
}

int main() {
    // 从 volatile 读取，防止编译器把循环直接折叠成公式
    volatile long long hot_n_src = 100000000LL;
    volatile long long cold_n_src = 2000000LL;
    const long long hot_n = hot_n_src;
    const long long cold_n = cold_n_src;

    long long a = hot(hot_n);
    long long b = cold(cold_n);
    g_sink = a + b;

    std::cout << "hot(" << hot_n << ")  = " << a << '\n';
    std::cout << "cold(" << cold_n << ") = " << b << '\n';
    std::cout << "sink           = " << g_sink << '\n';
    return 0;
}
