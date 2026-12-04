#ifndef STACK_H
#define STACK_H

#include <cstddef>
#include <stdexcept>

// 例 9-9 使用的顺序栈：底层是一块可增长的数组，只在栈顶操作。
template <class T>
class Stack {
public:
    Stack() : data_(nullptr), size_(0), capacity_(0) {}
    ~Stack() { delete[] data_; }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }

    void push(const T& value) {
        if (size_ == capacity_) {
            grow();
        }
        data_[size_] = value;
        ++size_;
    }

    void pop() {
        if (empty()) {
            throw std::underflow_error("pop on empty stack");
        }
        --size_;
    }

    T& top() {
        if (empty()) {
            throw std::underflow_error("top on empty stack");
        }
        return data_[size_ - 1];
    }

    const T& top() const {
        if (empty()) {
            throw std::underflow_error("top on empty stack");
        }
        return data_[size_ - 1];
    }

private:
    void grow() {
        std::size_t newCapacity = capacity_ == 0 ? 8 : capacity_ * 2;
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

#endif // STACK_H
