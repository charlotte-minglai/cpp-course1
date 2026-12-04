// 手写版本：用有序 vector 实现 int 版 SortedSet，逻辑直白
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

class SortedSet {
public:
    bool insert(int value) {
        std::vector<int>::iterator it =
            std::lower_bound(data_.begin(), data_.end(), value);
        if (it != data_.end() && *it == value) {
            return false;                 // 已存在
        }
        data_.insert(it, value);          // 插到正确位置，保持有序
        return true;
    }

    bool erase(int value) {
        std::vector<int>::iterator it =
            std::lower_bound(data_.begin(), data_.end(), value);
        if (it == data_.end() || *it != value) {
            return false;
        }
        data_.erase(it);
        return true;
    }

    bool contains(int value) const {
        return std::binary_search(data_.begin(), data_.end(), value);
    }

    std::size_t size() const { return data_.size(); }
    bool empty() const { return data_.empty(); }

    int min() const { return data_.front(); }
    int max() const { return data_.back(); }

    void print(const std::string& label) const {
        std::cout << label << "：{";
        for (std::size_t i = 0; i < data_.size(); ++i) {
            if (i) std::cout << ", ";
            std::cout << data_[i];
        }
        std::cout << "}\n";
    }

private:
    std::vector<int> data_;               // 始终升序且无重复
};

int main() {
    SortedSet numbers;
    int values[] = {5, 3, 8, 3, 1, 9, 5};
    for (int i = 0; i < 7; ++i) {
        int value = values[i];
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
    numbers.print("numbers");

    std::cout << "手写版只支持 int；插入/删除是 O(n) 的搬移，查找是 O(log n)。\n";
    return 0;
}
