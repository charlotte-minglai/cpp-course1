#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <vector>

// 矩阵基类：封装行数、列数和二维数据，并提供常用的行操作。
class Matrix {
protected:
    int rows_;
    int cols_;
    std::vector<std::vector<double>> a_;

public:
    Matrix(int rows, int cols);
    explicit Matrix(const std::vector<std::vector<double>>& data);
    virtual ~Matrix() = default;

    int rows() const { return rows_; }
    int cols() const { return cols_; }

    double& at(int i, int j) { return a_.at(static_cast<std::size_t>(i)).at(static_cast<std::size_t>(j)); }
    double at(int i, int j) const { return a_.at(static_cast<std::size_t>(i)).at(static_cast<std::size_t>(j)); }

    void setRow(int i, const std::vector<double>& row);
    void swapRows(int i, int j);
    void print(std::ostream& os = std::cout) const;
};

#endif
