// AI/Cursor 风格版本：模板化 Matrix，带运算符重载、维度检查和异常
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T>
class Matrix {
public:
    Matrix() : rows_(0), cols_(0) {}

    Matrix(std::size_t rows, std::size_t cols, const T& init = T())
        : rows_(rows), cols_(cols), data_(rows, std::vector<T>(cols, init)) {}

    Matrix(std::initializer_list<std::initializer_list<T>> rows) {
        rows_ = rows.size();
        cols_ = rows_ == 0 ? 0 : rows.begin()->size();
        data_.reserve(rows_);
        for (const auto& row : rows) {
            if (row.size() != cols_) {
                throw std::invalid_argument("Matrix: 每行长度必须一致");
            }
            data_.emplace_back(row.begin(), row.end());
        }
    }

    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }

    T& at(std::size_t r, std::size_t c) { return data_.at(r).at(c); }
    const T& at(std::size_t r, std::size_t c) const { return data_.at(r).at(c); }

    Matrix operator+(const Matrix& rhs) const {
        requireSameShape(rhs);
        Matrix result(rows_, cols_);
        for (std::size_t i = 0; i < rows_; ++i) {
            for (std::size_t j = 0; j < cols_; ++j) {
                result.data_[i][j] = data_[i][j] + rhs.data_[i][j];
            }
        }
        return result;
    }

    Matrix operator*(const Matrix& rhs) const {
        if (cols_ != rhs.rows_) {
            throw std::invalid_argument("Matrix: 左矩阵列数 != 右矩阵行数");
        }
        Matrix result(rows_, rhs.cols_);
        for (std::size_t i = 0; i < rows_; ++i) {
            for (std::size_t k = 0; k < cols_; ++k) {
                for (std::size_t j = 0; j < rhs.cols_; ++j) {
                    result.data_[i][j] += data_[i][k] * rhs.data_[k][j];
                }
            }
        }
        return result;
    }

    Matrix transpose() const {
        Matrix result(cols_, rows_);
        for (std::size_t i = 0; i < rows_; ++i) {
            for (std::size_t j = 0; j < cols_; ++j) {
                result.data_[j][i] = data_[i][j];
            }
        }
        return result;
    }

    static Matrix identity(std::size_t n) {
        Matrix result(n, n, T());
        for (std::size_t i = 0; i < n; ++i) {
            result.data_[i][i] = static_cast<T>(1);
        }
        return result;
    }

private:
    std::size_t rows_;
    std::size_t cols_;
    std::vector<std::vector<T>> data_;

    void requireSameShape(const Matrix& rhs) const {
        if (rows_ != rhs.rows_ || cols_ != rhs.cols_) {
            throw std::invalid_argument("Matrix: 加法要求维度相同");
        }
    }
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const Matrix<T>& m) {
    for (std::size_t i = 0; i < m.rows(); ++i) {
        for (std::size_t j = 0; j < m.cols(); ++j) {
            os << m.at(i, j) << (j + 1 == m.cols() ? "" : " ");
        }
        os << "\n";
    }
    return os;
}

int main() {
    Matrix<int> a{{1, 2}, {3, 4}};
    Matrix<int> b{{5, 6}, {7, 8}};

    std::cout << "A =\n" << a;
    std::cout << "B =\n" << b;
    std::cout << "A + B =\n" << (a + b);
    std::cout << "A * B =\n" << (a * b);
    std::cout << "A 的转置 =\n" << a.transpose();
    std::cout << "3 阶单位阵 =\n" << Matrix<int>::identity(3);

    try {
        Matrix<int> bad = a + Matrix<int>::identity(3);
        std::cout << bad;
    } catch (const std::exception& e) {
        std::cout << "维度检查生效：" << e.what() << "\n";
    }
    return 0;
}
