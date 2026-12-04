#ifndef FACTORIAL_H
#define FACTORIAL_H

// 编译期阶乘：主模板递归展开，N=0 时用全特化终止递归。
// 模板的定义必须放在头文件中，使用处才能看到主模板和特化。
template <int N>
struct Factorial {
    static constexpr long long VALUE = static_cast<long long>(N) * Factorial<N - 1>::VALUE;
};

// 终止条件：0! = 1。没有这个特化，Factorial<0> 会继续实例化 Factorial<-1>，
// 递归永远不会停止（编译期报“模板实例化深度超过最大值”）。
template <>
struct Factorial<0> {
    static constexpr long long VALUE = 1;
};

#endif // FACTORIAL_H
