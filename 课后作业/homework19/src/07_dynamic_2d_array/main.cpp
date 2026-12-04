// 挑战题 7：二维动态数组封装类，构造 new[]、析构逐行 delete[]
#include <iostream>
#include <utility>
using namespace std;

class Matrix {
public:
    Matrix(int rows, int cols)
        : data_(new int*[rows]), rows_(rows), cols_(cols) {
        for (int i = 0; i < rows_; ++i) {
            data_[i] = new int[cols_]();  // 每行零初始化
        }
    }

    Matrix(const Matrix& other)
        : data_(new int*[other.rows_]), rows_(other.rows_), cols_(other.cols_) {
        for (int i = 0; i < rows_; ++i) {
            data_[i] = new int[cols_];
            for (int j = 0; j < cols_; ++j) {
                data_[i][j] = other.data_[i][j];
            }
        }
    }

    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            Matrix tmp(other);  // 拷贝构造成功后再交换，异常安全
            swap(tmp);
        }
        return *this;
    }

    ~Matrix() {
        for (int i = 0; i < rows_; ++i) {
            delete[] data_[i];  // 逐行释放
        }
        delete[] data_;         // 再释放行指针数组
    }

    int& at(int i, int j) { return data_[i][j]; }
    int at(int i, int j) const { return data_[i][j]; }
    int rows() const { return rows_; }
    int cols() const { return cols_; }

    void print(const char* title) const {
        cout << title << endl;
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                cout << at(i, j) << (j == cols_ - 1 ? '\n' : ' ');
            }
        }
    }

private:
    void swap(Matrix& other) noexcept {
        std::swap(rows_, other.rows_);
        std::swap(cols_, other.cols_);
        std::swap(data_, other.data_);
    }

    int** data_;
    int rows_;
    int cols_;
};

int main() {
    Matrix m(3, 4);
    for (int i = 0; i < m.rows(); ++i) {
        for (int j = 0; j < m.cols(); ++j) {
            m.at(i, j) = i * 10 + j;
        }
    }
    m.print("原矩阵 m(3x4)：");

    Matrix copy(m);
    copy.at(0, 0) = 999;
    copy.print("深拷贝并修改 copy(0,0)=999：");
    m.print("原矩阵 m 不受影响：");

    Matrix assigned(1, 1);
    assigned = m;
    assigned.print("拷贝赋值后的 assigned：");
    return 0;
}
