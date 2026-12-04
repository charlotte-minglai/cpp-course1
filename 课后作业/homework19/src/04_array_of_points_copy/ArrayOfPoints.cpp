#include "ArrayOfPoints.h"

ArrayOfPoints::ArrayOfPoints(int n) : points_(new Point[n]), size_(n) {}

// 若使用编译器生成的浅拷贝，两个 ArrayOfPoints 会指向同一块 Point 数组，
// 析构时同一块内存被 delete[] 两次，程序崩溃。这里显式深拷贝。
ArrayOfPoints::ArrayOfPoints(const ArrayOfPoints& other)
    : points_(new Point[other.size_]), size_(other.size_) {
    for (int i = 0; i < size_; ++i) {
        points_[i] = other.points_[i];
    }
}

ArrayOfPoints& ArrayOfPoints::operator=(const ArrayOfPoints& other) {
    if (this != &other) {
        // 先申请并拷贝新内存，成功后再释放旧内存，保证异常安全
        Point* newPoints = new Point[other.size_];
        for (int i = 0; i < other.size_; ++i) {
            newPoints[i] = other.points_[i];
        }
        delete[] points_;
        points_ = newPoints;
        size_ = other.size_;
    }
    return *this;
}

ArrayOfPoints::~ArrayOfPoints() {
    delete[] points_;
}

int ArrayOfPoints::size() const { return size_; }

Point& ArrayOfPoints::operator[](int i) { return points_[i]; }

const Point& ArrayOfPoints::operator[](int i) const { return points_[i]; }
