// 手写版本：固定 double 的 Matrix，只实现题目要求的加法、乘法和打印
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class Matrix {
public:
    Matrix(int rows, int cols)
        : rows_(rows), cols_(cols), data_(rows, std::vector<double>(cols, 0.0)) {}

    void set(int r, int c, double v) { data_.at(r).at(c) = v; }
    double get(int r, int c) const { return data_.at(r).at(c); }
    int rows() const { return rows_; }
    int cols() const { return cols_; }

    Matrix add(const Matrix& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::invalid_argument("add: 维度不同");
        }
        Matrix result(rows_, cols_);
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                result.data_[i][j] = data_[i][j] + other.data_[i][j];
            }
        }
        return result;
    }

    Matrix multiply(const Matrix& other) const {
        if (cols_ != other.rows_) {
            throw std::invalid_argument("multiply: 维度不匹配");
        }
        Matrix result(rows_, other.cols_);
        for (int i = 0; i < rows_; ++i) {
            for (int k = 0; k < cols_; ++k) {
                for (int j = 0; j < other.cols_; ++j) {
                    result.data_[i][j] += data_[i][k] * other.data_[k][j];
                }
            }
        }
        return result;
    }

    void print(const std::string& title) const {
        std::cout << title << " =\n";
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                std::cout << data_[i][j] << (j + 1 == cols_ ? "" : " ");
            }
            std::cout << "\n";
        }
    }

private:
    int rows_;
    int cols_;
    std::vector<std::vector<double>> data_;
};

int main() {
    Matrix a(2, 2), b(2, 2);
    double av[2][2] = {{1, 2}, {3, 4}};
    double bv[2][2] = {{5, 6}, {7, 8}};
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            a.set(i, j, av[i][j]);
            b.set(i, j, bv[i][j]);
        }
    }

    a.print("A");
    b.print("B");
    a.add(b).print("A + B");
    a.multiply(b).print("A * B");

    try {
        Matrix c(3, 3);
        a.add(c);
    } catch (const std::exception& e) {
        std::cout << "维度检查生效：" << e.what() << "\n";
    }
    return 0;
}
