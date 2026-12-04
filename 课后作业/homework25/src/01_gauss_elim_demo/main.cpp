#include "linearequ.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

namespace {

void printSolution(const std::vector<double>& x) {
    std::cout << "解: ";
    for (std::size_t i = 0; i < x.size(); ++i) {
        if (i != 0) {
            std::cout << ", ";
        }
        std::cout << "x" << (i + 1) << " = " << std::fixed << std::setprecision(6) << x[i];
    }
    std::cout << '\n';
}

double residualNorm(const Matrix& A, const std::vector<double>& b, const std::vector<double>& x) {
    double maxAbs = 0.0;
    for (int i = 0; i < A.rows(); ++i) {
        double r = b[static_cast<std::size_t>(i)];
        for (int j = 0; j < A.cols(); ++j) {
            r -= A.at(i, j) * x[static_cast<std::size_t>(j)];
        }
        if (std::fabs(r) > maxAbs) {
            maxAbs = std::fabs(r);
        }
    }
    return maxAbs;
}

void solveCase(const char* title, const Matrix& A, const std::vector<double>& b) {
    std::cout << "\n==== " << title << " ====\n";
    LinearEqu eq(A, b);
    std::cout << "增广矩阵 [A | b]:\n";
    eq.printAugmented();

    double det = eq.determinant();
    std::cout << "|A| = " << std::fixed << std::setprecision(6) << det;
    std::cout << "，奇异阈值 = " << std::scientific << std::setprecision(3)
              << eq.singularThreshold() << std::defaultfloat;
    std::cout << "，判定为" << (eq.isSingular() ? "奇异" : "非奇异") << "\n";

    std::vector<double> x;
    if (!eq.solve(x)) {
        std::cout << "顺序消元遇到零主元，求解失败。\n";
        return;
    }
    printSolution(x);
    std::cout << "max|Ax-b| = " << std::scientific << std::setprecision(3)
              << residualNorm(A, b, x) << std::defaultfloat << "\n";
}

void comparePivot() {
    std::cout << "\n==== 小主元对比：A = [[1e-18, 1], [1, 1]], b = [1, 2] ====\n";
    Matrix A({{1e-18, 1.0}, {1.0, 1.0}});
    std::vector<double> b{1.0, 2.0};
    LinearEqu eq(A, b);

    std::vector<double> xNoPivot;
    std::vector<double> xPivot;
    bool ok1 = eq.solve(xNoPivot, false);
    bool ok2 = eq.solve(xPivot, true);

    std::cout << "不选主元（顺序消元）: ";
    if (ok1) {
        printSolution(xNoPivot);
    } else {
        std::cout << "失败\n";
    }
    std::cout << "列主元消元:         ";
    if (ok2) {
        printSolution(xPivot);
    } else {
        std::cout << "失败\n";
    }
    std::cout << "精确解约为 x1 = 1, x2 = 1（x1 的理论值为 1 - 1e-18）。\n";
    std::cout << "顺序消元把 1e-18 当作主元，乘数高达 1e18，舍入误差被放大，x1 变成 0。\n";
}

}  // namespace

int main() {
    Matrix A1({{2.0, 1.0, -1.0}, {-3.0, -1.0, 2.0}, {-2.0, 1.0, 2.0}});
    std::vector<double> b1{8.0, -11.0, -3.0};
    solveCase("例7-9 原始方程组", A1, b1);

    Matrix A2({{2.0, 1.0, 0.0}, {-3.0, -1.0, 2.0}, {-2.0, 1.0, 2.0}});
    solveCase("改变系数矩阵：a13 由 -1 改为 0，右端项不变", A2, b1);

    Matrix A3({{2.0, 1.0, -1.0}, {4.0, 2.0, -2.0}, {1.0, 1.0, 1.0}});
    std::vector<double> b3{8.0, 16.0, 3.0};
    solveCase("系数矩阵行相关（第 2 行 = 2 × 第 1 行）", A3, b3);

    comparePivot();
    return 0;
}
