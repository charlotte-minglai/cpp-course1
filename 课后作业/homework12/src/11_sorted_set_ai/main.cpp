// AI/Cursor 风格版本：基于 std::set 的通用 SortedSet，带迭代器和运算符重载
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>

template <typename T>
class SortedSet {
public:
    typedef typename std::set<T>::iterator iterator;
    typedef typename std::set<T>::const_iterator const_iterator;

    SortedSet() = default;

    // 返回是否真正插入了新元素（重复元素返回 false）
    bool insert(const T& value) {
        return data_.insert(value).second;
    }

    // 批量插入
    template <typename InputIt>
    void insert(InputIt first, InputIt last) {
        data_.insert(first, last);
    }

    bool erase(const T& value) {
        return data_.erase(value) > 0;
    }

    bool contains(const T& value) const {
        return data_.find(value) != data_.end();
    }

    std::size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }

    const T& min() const {
        if (empty()) throw std::logic_error("SortedSet::min: 集合为空");
        return *data_.begin();
    }

    const T& max() const {
        if (empty()) throw std::logic_error("SortedSet::max: 集合为空");
        return *data_.rbegin();
    }

    iterator begin() { return data_.begin(); }
    iterator end() { return data_.end(); }
    const_iterator begin() const { return data_.begin(); }
    const_iterator end() const { return data_.end(); }

    void print(const std::string& label) const {
        std::cout << label << "：{";
        bool first = true;
        for (const auto& value : data_) {
            if (!first) std::cout << ", ";
            std::cout << value;
            first = false;
        }
        std::cout << "}\n";
    }

private:
    std::set<T> data_;
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const SortedSet<T>& set) {
    os << "{";
    bool first = true;
    for (const auto& value : set) {
        if (!first) os << ", ";
        os << value;
        first = false;
    }
    os << "}";
    return os;
}

int main() {
    SortedSet<int> numbers;
    int values[] = {5, 3, 8, 3, 1, 9, 5};
    for (int value : values) {
        std::cout << "insert(" << value << ") -> "
                  << (numbers.insert(value) ? "新增" : "重复，忽略") << "\n";
    }

    numbers.print("numbers");
    std::cout << "size = " << numbers.size()
              << "，min = " << numbers.min()
              << "，max = " << numbers.max() << "\n";
    std::cout << "contains(8) = " << (numbers.contains(8) ? "true" : "false")
              << "，contains(7) = " << (numbers.contains(7) ? "true" : "false") << "\n";
    std::cout << "erase(8) = " << (numbers.erase(8) ? "成功" : "不存在") << "\n";
    std::cout << "erase(8) 再来一次 = " << (numbers.erase(8) ? "成功" : "不存在") << "\n";
    std::cout << "numbers = " << numbers << "\n";

    SortedSet<std::string> words;
    words.insert("pear");
    words.insert("apple");
    words.insert("orange");
    words.insert("apple");
    words.print("words");
    std::cout << "words.min() = " << words.min()
              << "，words.max() = " << words.max() << "\n";
    return 0;
}
