// L3「让 AI 写 benchmark」——AI 风格版本
// 特点：模板化计时器、多样本统计（最小值 / 均值 / 标准差）、表格输出。
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string_view>

constexpr long long kIterations = 50000000LL;
constexpr int kSamples = 3;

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

struct Result {
    std::string_view name;
    double min_ms;
    double mean_ms;
    double stddev_ms;
    long long checksum;
};

template <typename Fn>
Result benchmark(std::string_view name, Fn&& body) {
    std::array<double, kSamples> samples{};
    long long checksum = 0;
    for (int i = 0; i < kSamples; ++i) {
        const auto start = std::chrono::steady_clock::now();
        checksum = body();
        const auto stop = std::chrono::steady_clock::now();
        samples[i] =
            std::chrono::duration<double, std::milli>(stop - start).count();
    }
    const double sum = std::accumulate(samples.begin(), samples.end(), 0.0);
    const double mean = sum / kSamples;
    double variance = 0.0;
    for (double s : samples) variance += (s - mean) * (s - mean);
    variance /= kSamples;
    return {name, *std::min_element(samples.begin(), samples.end()), mean,
            std::sqrt(variance), checksum};
}

int main() {
    volatile long long seed_src = 12345;
    const long long seed = seed_src;

    const std::array<Result, 3> results = {
        benchmark("function call", [&] {
            long long s = 0;
            for (long long i = 1; i <= kIterations; ++i) s += step_call(i, seed);
            return s;
        }),
        benchmark("inline", [&] {
            long long s = 0;
            for (long long i = 1; i <= kIterations; ++i)
                s += step_inline(i, seed);
            return s;
        }),
        benchmark("macro", [&] {
            long long s = 0;
            for (long long i = 1; i <= kIterations; ++i)
                s += STEP_MACRO(i, seed);
            return s;
        }),
    };

    std::cout << "iterations = " << kIterations << ", samples = " << kSamples
              << '\n';
    std::cout << std::left << std::setw(16) << "variant" << std::right
              << std::setw(12) << "min(ms)" << std::setw(12) << "mean(ms)"
              << std::setw(12) << "sd(ms)" << std::setw(20) << "checksum"
              << '\n';
    std::cout << std::string(72, '-') << '\n';
    for (const Result& r : results) {
        std::cout << std::left << std::setw(16) << r.name << std::right
                  << std::fixed << std::setprecision(2) << std::setw(12)
                  << r.min_ms << std::setw(12) << r.mean_ms << std::setw(12)
                  << r.stddev_ms << std::setw(20) << r.checksum << '\n';
    }
    return 0;
}
