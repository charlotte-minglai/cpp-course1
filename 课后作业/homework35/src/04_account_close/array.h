#ifndef ARRAY_H
#define ARRAY_H

#include <cstddef>
#include <stdexcept>

// 例 9-4 风格的动态数组：add 时若容量不够，按翻倍策略扩容。
template <class T>
class Array {
public:
    Array() : data_(nullptr), size_(0), capacity_(0) {}
    ~Array() { delete[] data_; }

    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    void add(const T& value) {
        if (size_ == capacity_) {
            grow();
        }
        data_[size_] = value;
        ++size_;
    }

    // 删除下标 index 的元素，后面的元素整体前移一格
    void removeAt(std::size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Array::removeAt");
        }
        for (std::size_t i = index; i + 1 < size_; ++i) {
            data_[i] = data_[i + 1];
        }
        --size_;
    }

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }

    T& operator[](std::size_t index) { return data_[index]; }
    const T& operator[](std::size_t index) const { return data_[index]; }

private:
    void grow() {
        std::size_t newCapacity = capacity_ == 0 ? 4 : capacity_ * 2;
        T* newData = new T[newCapacity];
        for (std::size_t i = 0; i < size_; ++i) {
            newData[i] = data_[i];
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

    T* data_;
    std::size_t size_;
    std::size_t capacity_;
};

#endif // ARRAY_H
