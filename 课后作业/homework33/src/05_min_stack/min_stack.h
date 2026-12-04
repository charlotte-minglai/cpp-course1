#ifndef MIN_STACK_H
#define MIN_STACK_H

#include <algorithm>
#include <stdexcept>
#include <vector>

// 支持 O(1) 取最小值的栈：主栈之外再维护一个“辅助栈”，
// 辅助栈的第 i 个元素 = 主栈前 i+1 个元素中的最小值。
template <class T>
class MinStack {
public:
    void push(const T& value) {
        data_.push_back(value);
        if (minAux_.empty()) {
            minAux_.push_back(value);
        } else {
            minAux_.push_back(std::min(value, minAux_.back()));
        }
    }

    void pop() {
        if (empty()) {
            throw std::underflow_error("pop on empty MinStack");
        }
        data_.pop_back();
        minAux_.pop_back(); // 两个栈必须同步弹出，保持层与层对应
    }

    T top() const {
        if (empty()) {
            throw std::underflow_error("top on empty MinStack");
        }
        return data_.back();
    }

    // 辅助栈栈顶就是当前全部元素的最小值，因此是 O(1)
    T getMin() const {
        if (empty()) {
            throw std::underflow_error("getMin on empty MinStack");
        }
        return minAux_.back();
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }

    const std::vector<T>& data() const { return data_; }
    const std::vector<T>& minAux() const { return minAux_; }

private:
    std::vector<T> data_;
    std::vector<T> minAux_;
};

#endif // MIN_STACK_H
