// 设计一个 String 类：所有只读接口都用 const 修饰，并提供配套的非 const 修改接口。
#include <cstddef>
#include <cstring>
#include <iostream>
#include <stdexcept>

class String {
public:
    String() : data_(new char[1]), size_(0) { data_[0] = '\0'; }

    String(const char* s) : size_(s ? std::strlen(s) : 0) {
        data_ = new char[size_ + 1];
        std::memcpy(data_, s ? s : "", size_ + 1);
    }

    String(const String& other) : data_(new char[other.size_ + 1]), size_(other.size_) {
        std::memcpy(data_, other.data_, size_ + 1);
    }

    String& operator=(const String& other) {
        if (this != &other) {
            char* newData = new char[other.size_ + 1];
            std::memcpy(newData, other.data_, other.size_ + 1);
            delete[] data_;
            data_ = newData;
            size_ = other.size_;
        }
        return *this;
    }

    ~String() { delete[] data_; }

    // ---- 只读接口：全部 const ----
    std::size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    const char* c_str() const { return data_; }
    const char& operator[](std::size_t index) const { return data_[index]; }
    char at(std::size_t index) const {
        if (index >= size_) throw std::out_of_range("String::at 下标越界");
        return data_[index];
    }
    std::size_t find(char ch) const {
        for (std::size_t i = 0; i < size_; ++i)
            if (data_[i] == ch) return i;
        return npos;
    }
    String substr(std::size_t pos, std::size_t count = npos) const {
        if (pos > size_) throw std::out_of_range("String::substr 位置越界");
        std::size_t n = (count < size_ - pos) ? count : (size_ - pos);
        char* buffer = new char[n + 1];
        std::memcpy(buffer, data_ + pos, n);
        buffer[n] = '\0';
        String result(buffer);
        delete[] buffer;
        return result;
    }
    bool operator==(const String& rhs) const {
        return size_ == rhs.size_ &&
               std::memcmp(data_, rhs.data_, size_) == 0;
    }
    bool operator!=(const String& rhs) const { return !(*this == rhs); }
    bool operator<(const String& rhs) const {
        return std::strcmp(c_str(), rhs.c_str()) < 0;
    }
    String operator+(const String& rhs) const {
        String result(*this);
        result += rhs;
        return result;
    }

    // ---- 修改接口：非 const ----
    char& operator[](std::size_t index) { return data_[index]; }
    String& operator+=(const String& rhs) {
        char* newData = new char[size_ + rhs.size_ + 1];
        std::memcpy(newData, data_, size_);
        std::memcpy(newData + size_, rhs.data_, rhs.size_ + 1);
        delete[] data_;
        data_ = newData;
        size_ += rhs.size_;
        return *this;
    }

    static const std::size_t npos = static_cast<std::size_t>(-1);

private:
    char* data_;
    std::size_t size_;
};

const std::size_t String::npos;

std::ostream& operator<<(std::ostream& os, const String& s) {
    return os << s.c_str();
}

int main() {
    std::cout << std::boolalpha;

    const String greeting("Hello");        // 常对象，只读接口全部可调用
    String name("World");

    std::cout << "greeting = " << greeting
              << "，size = " << greeting.size()
              << "，empty = " << greeting.empty() << '\n';
    std::cout << "greeting[1] = " << greeting[1] << '\n';

    String joined = greeting + String(", ") + name + String("!");
    std::cout << "joined = " << joined
              << "，size = " << joined.size() << '\n';

    std::cout << "find('W') = " << joined.find('W') << '\n';
    std::cout << "substr(7, 5) = " << joined.substr(7, 5) << '\n';

    std::cout << "String(\"abc\") == String(\"abc\") : "
              << (String("abc") == String("abc")) << '\n';
    std::cout << "String(\"abc\") <  String(\"abd\") : "
              << (String("abc") < String("abd")) << '\n';
    std::cout << "空串.empty() = " << String().empty() << '\n';

    joined[0] = 'h';                       // 非 const 对象使用非 const operator[]
    std::cout << "修改后 joined = " << joined << '\n';

    const String& ref = joined;            // 通过常引用只能读
    std::cout << "常引用 ref[0] = " << ref[0]
              << "，ref.size() = " << ref.size() << '\n';

    try {
        std::cout << greeting.at(99) << '\n';
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << '\n';
    }
    return 0;
}
