#ifndef LINEAREQU_H
#define LINEAREQU_H

#include "matrix.h"

#include <vector>

// 线性方程组 Ax=b。A 的部分直接复用基类 Matrix 的存储与操作，
// 派生类只新增右端项 b 和求解、行列式、奇异性判断等逻辑。
class LinearEqu : public Matrix {
private:
    std::vector<double> b_;

public:
    LinearEqu(const Matrix& A, const std::vector<double>& b);

    const std::vector<double>& rhs() const { return b_; }

    void printAugmented(std::ostream& os = std::cout) const;

    // 用带行交换的高斯消去法计算行列式。
    double determinant() const;

    // 奇异性判断的阈值：eps * (矩阵元素最大绝对值)^n。
    // 用相对尺度而不是绝对阈值，避免矩阵整体缩放导致误判。
    double singularThreshold(double eps = 1e-9) const;
    bool isSingular(double eps = 1e-9) const;

    // 求解。partialPivot=false 时按顺序消元（不选主元），用于对比数值稳定性。
    // 返回 false 表示主元为 0，无法继续消元。
    bool solve(std::vector<double>& solution, bool partialPivot = true) const;
};

#endif
