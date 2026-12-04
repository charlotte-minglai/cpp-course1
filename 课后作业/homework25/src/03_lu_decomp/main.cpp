#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

// 第 6 题的拓展验证：用列主元 Doolittle 分解展示 PA = LU，
// 并说明 LU 分解与高斯消去法是同一算法的两种写法。
struct Mat {
    int n;
    std::vector<std::vector<double>> a;

    explicit Mat(int size)
        : n(size), a(static_cast<std::size_t>(size), std::vector<double>(static_cast<std::size_t>(size), 0.0)) {}
    Mat(const std::vector<std::vector<double>>& data) : n(static_cast<int>(data.size())), a(data) {}

    double& at(int i, int j) { return a.at(static_cast<std::size_t>(i)).at(static_cast<std::size_t>(j)); }
    double at(int i, int j) const { return a.at(static_cast<std::size_t>(i)).at(static_cast<std::size_t>(j)); }

    void swapRows(int i, int j) { std::swap(a.at(static_cast<std::size_t>(i)), a.at(static_cast<std::size_t>(j))); }

    void print(const char* name) const {
        std::cout << name << ":\n";
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                std::cout << std::setw(11) << std::fixed << std::setprecision(4) << at(i, j);
            }
            std::cout << '\n';
        }
    }
};

bool luDecompose(const Mat& A, Mat& L, Mat& U, std::vector<int>& perm) {
    int n = A.n;
    Mat W(A);
    L = Mat(n);
    U = Mat(n);
    perm.resize(static_cast<std::size_t>(n));
    std::iota(perm.begin(), perm.end(), 0);

    for (int i = 0; i < n; ++i) {
        L.at(i, i) = 1.0;
    }

    for (int k = 0; k < n; ++k) {
        int pivot = k;
        for (int i = k + 1; i < n; ++i) {
            if (std::fabs(W.at(i, k)) > std::fabs(W.at(pivot, k))) {
                pivot = i;
            }
        }
        if (std::fabs(W.at(pivot, k)) < 1e-300) {
            return false;
        }
        if (pivot != k) {
            W.swapRows(pivot, k);
            // 已经算出的 L 的乘数也要跟着换行，否则 PA = LU 不成立。
            for (int j = 0; j < k; ++j) {
                std::swap(L.at(pivot, j), L.at(k, j));
            }
            std::swap(perm[static_cast<std::size_t>(pivot)], perm[static_cast<std::size_t>(k)]);
        }

        for (int i = k + 1; i < n; ++i) {
            double factor = W.at(i, k) / W.at(k, k);
            L.at(i, k) = factor;
            W.at(i, k) = 0.0;
            for (int j = k + 1; j < n; ++j) {
                W.at(i, j) -= factor * W.at(k, j);
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            U.at(i, j) = W.at(i, j);
        }
    }
    return true;
}

std::vector<double> luSolve(const Mat& L, const Mat& U, const std::vector<int>& perm,
                            const std::vector<double>& b) {
    int n = L.n;
    std::vector<double> pb(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        pb[static_cast<std::size_t>(i)] = b[static_cast<std::size_t>(perm[static_cast<std::size_t>(i)])];
    }

    std::vector<double> y(static_cast<std::size_t>(n), 0.0);
    for (int i = 0; i < n; ++i) {
        double sum = pb[static_cast<std::size_t>(i)];
        for (int j = 0; j < i; ++j) {
            sum -= L.at(i, j) * y[static_cast<std::size_t>(j)];
        }
        y[static_cast<std::size_t>(i)] = sum;  // L 的对角元为 1
    }

    std::vector<double> x(static_cast<std::size_t>(n), 0.0);
    for (int i = n - 1; i >= 0; --i) {
        double sum = y[static_cast<std::size_t>(i)];
        for (int j = i + 1; j < n; ++j) {
            sum -= U.at(i, j) * x[static_cast<std::size_t>(j)];
        }
        x[static_cast<std::size_t>(i)] = sum / U.at(i, i);
    }
    return x;
}

std::vector<double> gaussSolve(const Mat& A, const std::vector<double>& b) {
    Mat W(A);
    std::vector<double> rhs = b;
    int n = A.n;
    for (int k = 0; k < n; ++k) {
        int pivot = k;
        for (int i = k + 1; i < n; ++i) {
            if (std::fabs(W.at(i, k)) > std::fabs(W.at(pivot, k))) {
                pivot = i;
            }
        }
        if (pivot != k) {
            W.swapRows(pivot, k);
            std::swap(rhs[static_cast<std::size_t>(pivot)], rhs[static_cast<std::size_t>(k)]);
        }
        for (int i = k + 1; i < n; ++i) {
            double factor = W.at(i, k) / W.at(k, k);
            for (int j = k; j < n; ++j) {
                W.at(i, j) -= factor * W.at(k, j);
            }
            rhs[static_cast<std::size_t>(i)] -= factor * rhs[static_cast<std::size_t>(k)];
        }
    }
    std::vector<double> x(static_cast<std::size_t>(n), 0.0);
    for (int i = n - 1; i >= 0; --i) {
        double sum = rhs[static_cast<std::size_t>(i)];
        for (int j = i + 1; j < n; ++j) {
            sum -= W.at(i, j) * x[static_cast<std::size_t>(j)];
        }
        x[static_cast<std::size_t>(i)] = sum / W.at(i, i);
    }
    return x;
}

int main() {
    Mat A({{2.0, 1.0, -1.0}, {-3.0, -1.0, 2.0}, {-2.0, 1.0, 2.0}});
    std::vector<double> b{8.0, -11.0, -3.0};
    A.print("A");

    Mat L(3), U(3);
    std::vector<int> perm;
    if (!luDecompose(A, L, U, perm)) {
        std::cout << "分解失败：矩阵奇异。\n";
        return 1;
    }

    std::cout << "置换向量 perm = [";
    for (std::size_t i = 0; i < perm.size(); ++i) {
        if (i != 0) {
            std::cout << ", ";
        }
        std::cout << perm[i];
    }
    std::cout << "]（(PA) 的第 i 行 = A 的第 perm[i] 行）\n";

    L.print("L");
    U.print("U");

    double maxDiff = 0.0;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double lu = 0.0;
            for (int k = 0; k < 3; ++k) {
                lu += L.at(i, k) * U.at(k, j);
            }
            double diff = std::fabs(A.at(perm[static_cast<std::size_t>(i)], j) - lu);
            if (diff > maxDiff) {
                maxDiff = diff;
            }
        }
    }
    std::cout << "max|PA - LU| = " << std::scientific << std::setprecision(3) << maxDiff
              << std::defaultfloat << '\n';

    int inversions = 0;
    for (std::size_t i = 0; i < perm.size(); ++i) {
        for (std::size_t j = i + 1; j < perm.size(); ++j) {
            if (perm[i] > perm[j]) {
                ++inversions;
            }
        }
    }
    double det = (inversions % 2 == 0) ? 1.0 : -1.0;
    for (int i = 0; i < 3; ++i) {
        det *= U.at(i, i);
    }
    std::cout << "det(A) = " << std::fixed << std::setprecision(6) << det << "（符号由置换奇偶性 "
              << (inversions % 2 == 0 ? "偶" : "奇") << " 决定）\n";

    std::vector<double> xLu = luSolve(L, U, perm, b);
    std::vector<double> xGauss = gaussSolve(A, b);

    std::cout << "LU 求解（Ly = Pb，再 Ux = y）: ";
    for (int i = 0; i < 3; ++i) {
        if (i != 0) {
            std::cout << ", ";
        }
        std::cout << "x" << (i + 1) << " = " << std::fixed << std::setprecision(6)
                  << xLu[static_cast<std::size_t>(i)];
    }
    std::cout << "\n";

    double maxXDiff = 0.0;
    for (int i = 0; i < 3; ++i) {
        maxXDiff = std::max(maxXDiff, std::fabs(xLu[static_cast<std::size_t>(i)] - xGauss[static_cast<std::size_t>(i)]));
    }
    std::cout << "与直接高斯消去法解的最大差异 = " << std::scientific << std::setprecision(3)
              << maxXDiff << std::defaultfloat << '\n';
    return 0;
}
