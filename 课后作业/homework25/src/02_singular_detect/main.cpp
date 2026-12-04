#include "linearequ.h"

#include <iomanip>
#include <iostream>
#include <vector>

namespace {

void analyze(const char* title, const Matrix& A, const std::vector<double>& b) {
    std::cout << "\n==== " << title << " ====\n";
    LinearEqu eq(A, b);
    double det = eq.determinant();
    double threshold = eq.singularThreshold();
    bool singular = eq.isSingular();

    std::cout << "|A| = " << std::scientific << std::setprecision(6) << det << '\n';
    std::cout << "判定阈值 = eps*max|a_ij|^n = " << threshold << "（eps = 1e-9, n = "
              << A.rows() << "）\n";
    if (!singular) {
        std::cout << "结论: 非奇异（存在唯一解）\n";
    } else if (det == 0.0) {
        std::cout << "结论: 奇异（|A| 精确为 0，不存在唯一解）\n";
    } else {
        std::cout << "结论: 数值奇异（|A| 低于阈值，矩阵接近奇异/病态）\n";
    }

    std::vector<double> x;
    if (eq.solve(x)) {
        std::cout << "求解成功: ";
        for (std::size_t i = 0; i < x.size(); ++i) {
            if (i != 0) {
                std::cout << ", ";
            }
            std::cout << "x" << (i + 1) << " = " << x[i];
        }
        std::cout << '\n';
    } else {
        std::cout << "求解失败: 消元过程中出现零主元。\n";
    }
    std::cout << std::defaultfloat;
}

}  // namespace

int main() {
    Matrix wellConditioned({{2.0, 1.0, -1.0}, {-3.0, -1.0, 2.0}, {-2.0, 1.0, 2.0}});
    analyze("普通非奇异矩阵", wellConditioned, {8.0, -11.0, -3.0});

    Matrix singular({{2.0, 1.0, -1.0}, {4.0, 2.0, -2.0}, {1.0, 1.0, 1.0}});
    analyze("行相关矩阵（第 2 行 = 2 × 第 1 行）", singular, {8.0, 16.0, 3.0});

    Matrix nearlySingular({{1.0, 2.0, 3.0}, {4.0, 5.0, 6.0}, {7.0, 8.0, 9.000000000001}});
    analyze("近奇异矩阵（1..9 的末元素加 1e-12）", nearlySingular, {1.0, 2.0, 3.0});

    Matrix scaled({{1e-4, 0.0, 0.0}, {0.0, 1e-4, 0.0}, {0.0, 0.0, 1e-4}});
    analyze("整体缩小 1e-4 的单位矩阵（条件数仍为 1）", scaled, {1e-4, 2e-4, 3e-4});

    Matrix zero({{0.0, 0.0}, {0.0, 0.0}});
    analyze("零矩阵", zero, {1.0, 2.0});

    return 0;
}
