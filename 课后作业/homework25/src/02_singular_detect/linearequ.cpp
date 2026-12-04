#include "linearequ.h"

#include <cmath>
#include <iomanip>
#include <stdexcept>

LinearEqu::LinearEqu(const Matrix& A, const std::vector<double>& b)
    : Matrix(A), b_(b) {
    if (rows_ != cols_) {
        throw std::invalid_argument("线性方程组的系数矩阵必须是方阵");
    }
    if (static_cast<int>(b_.size()) != rows_) {
        throw std::invalid_argument("右端项个数必须等于方程个数");
    }
}

void LinearEqu::printAugmented(std::ostream& os) const {
    std::ios::fmtflags oldFlags = os.flags();
    std::streamsize oldPrecision = os.precision();
    os << std::fixed << std::setprecision(4);
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            os << std::setw(11) << at(i, j);
        }
        os << "  |" << std::setw(11) << b_[static_cast<std::size_t>(i)] << '\n';
    }
    os.flags(oldFlags);
    os.precision(oldPrecision);
}

double LinearEqu::determinant() const {
    Matrix work(*this);
    double det = 1.0;
    int sign = 1;

    for (int k = 0; k < rows_; ++k) {
        int pivot = k;
        for (int i = k + 1; i < rows_; ++i) {
            if (std::fabs(work.at(i, k)) > std::fabs(work.at(pivot, k))) {
                pivot = i;
            }
        }
        if (std::fabs(work.at(pivot, k)) < 1e-300) {
            return 0.0;
        }
        if (pivot != k) {
            work.swapRows(pivot, k);
            sign = -sign;
        }
        det *= work.at(k, k);
        for (int i = k + 1; i < rows_; ++i) {
            double factor = work.at(i, k) / work.at(k, k);
            for (int j = k + 1; j < cols_; ++j) {
                work.at(i, j) -= factor * work.at(k, j);
            }
        }
    }
    return static_cast<double>(sign) * det;
}

double LinearEqu::singularThreshold(double eps) const {
    double scale = 0.0;
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            double v = std::fabs(at(i, j));
            if (v > scale) {
                scale = v;
            }
        }
    }
    return eps * std::pow(scale, static_cast<double>(rows_));
}

bool LinearEqu::isSingular(double eps) const {
    return std::fabs(determinant()) <= singularThreshold(eps);
}

bool LinearEqu::solve(std::vector<double>& solution, bool partialPivot) const {
    Matrix work(*this);
    std::vector<double> rhs = b_;

    for (int k = 0; k < rows_; ++k) {
        int pivot = k;
        if (partialPivot) {
            for (int i = k + 1; i < rows_; ++i) {
                if (std::fabs(work.at(i, k)) > std::fabs(work.at(pivot, k))) {
                    pivot = i;
                }
            }
        }
        // 这里只拦截“数值上为零”的主元；奇异性应结合行列式/条件数判断。
        if (std::fabs(work.at(pivot, k)) < 1e-300) {
            return false;
        }
        if (pivot != k) {
            work.swapRows(pivot, k);
            std::swap(rhs[static_cast<std::size_t>(pivot)], rhs[static_cast<std::size_t>(k)]);
        }

        for (int i = k + 1; i < rows_; ++i) {
            double factor = work.at(i, k) / work.at(k, k);
            work.at(i, k) = 0.0;
            for (int j = k + 1; j < cols_; ++j) {
                work.at(i, j) -= factor * work.at(k, j);
            }
            rhs[static_cast<std::size_t>(i)] -= factor * rhs[static_cast<std::size_t>(k)];
        }
    }

    solution.assign(static_cast<std::size_t>(rows_), 0.0);
    for (int i = rows_ - 1; i >= 0; --i) {
        double sum = rhs[static_cast<std::size_t>(i)];
        for (int j = i + 1; j < cols_; ++j) {
            sum -= work.at(i, j) * solution[static_cast<std::size_t>(j)];
        }
        solution[static_cast<std::size_t>(i)] = sum / work.at(i, i);
    }
    return true;
}
