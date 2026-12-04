#ifndef ARRAY_GROWTH_H
#define ARRAY_GROWTH_H

#include <cstddef>

// 例 9-4 的动态数组：append 时若容量已满就按策略扩容。
// 这里把“扩容多少”抽象成策略，便于对比“翻倍”和“+10”两种方案。

struct DoublePolicy {
    static int nextCapacity(int oldCapacity) {
        return oldCapacity == 0 ? 4 : oldCapacity * 2;
    }
    static const char* name() { return "翻倍 (2x)"; }
};

struct PlusTenPolicy {
    static int nextCapacity(int oldCapacity) {
        return oldCapacity == 0 ? 10 : oldCapacity + 10;
    }
    static const char* name() { return "每次 +10"; }
};

template <class T, class Policy>
class Array {
public:
    Array() : data_(nullptr), size_(0), capacity_(0),
              expansions_(0), copied_(0) {}

    ~Array() { delete[] data_; }

    // 禁止拷贝，避免同一块内存被 delete 两次（本题不需要拷贝语义）
    Array(const Array&) = delete;
    Array& operator=(const Array&) = delete;

    void append(const T& value) {
        if (size_ == capacity_) {
            grow();
        }
        data_[size_] = value;
        ++size_;
    }

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    std::size_t expansions() const { return expansions_; }
    std::size_t copiedElements() const { return copied_; }

    const T& operator[](std::size_t index) const { return data_[index]; }

private:
    void grow() {
        int newCapacity = Policy::nextCapacity(capacity_);
        T* newData = new T[newCapacity];
        // 扩容的代价：把旧元素逐个搬到新数组
        for (std::size_t i = 0; i < size_; ++i) {
            newData[i] = data_[i];
        }
        copied_ += size_;
        delete[] data_;
        data_ = newData;
        capacity_ = static_cast<std::size_t>(newCapacity);
        ++expansions_;
    }

    T* data_;
    std::size_t size_;
    std::size_t capacity_;
    std::size_t expansions_;
    std::size_t copied_;
};

#endif // ARRAY_GROWTH_H
