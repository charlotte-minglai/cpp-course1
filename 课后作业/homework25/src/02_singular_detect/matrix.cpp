#include "matrix.h"

#include <iomanip>
#include <stdexcept>

Matrix::Matrix(int rows, int cols)
    : rows_(rows), cols_(cols), a_(static_cast<std::size_t>(rows), std::vector<double>(static_cast<std::size_t>(cols), 0.0)) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("矩阵的行数和列数必须为正");
    }
}

Matrix::Matrix(const std::vector<std::vector<double>>& data)
    : rows_(static_cast<int>(data.size())), cols_(data.empty() ? 0 : static_cast<int>(data[0].size())), a_(data) {
    if (data.empty() || cols_ == 0) {
        throw std::invalid_argument("矩阵数据不能为空");
    }
    for (const auto& row : data) {
        if (static_cast<int>(row.size()) != cols_) {
            throw std::invalid_argument("矩阵各行的列数必须一致");
        }
    }
}

void Matrix::setRow(int i, const std::vector<double>& row) {
    if (static_cast<int>(row.size()) != cols_) {
        throw std::invalid_argument("赋值的行长度与矩阵列数不一致");
    }
    a_.at(static_cast<std::size_t>(i)) = row;
}

void Matrix::swapRows(int i, int j) {
    if (i == j) {
        return;
    }
    std::swap(a_.at(static_cast<std::size_t>(i)), a_.at(static_cast<std::size_t>(j)));
}

void Matrix::print(std::ostream& os) const {
    std::ios::fmtflags oldFlags = os.flags();
    std::streamsize oldPrecision = os.precision();
    os << std::fixed << std::setprecision(4);
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            os << std::setw(11) << a_[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)];
        }
        os << '\n';
    }
    os.flags(oldFlags);
    os.precision(oldPrecision);
}
