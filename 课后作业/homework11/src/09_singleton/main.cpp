// C++11 单例：用函数内的静态局部对象实现（Meyers Singleton）
#include <iostream>
#include <map>
#include <string>

class Configuration {
public:
    static Configuration& instance() {
        static Configuration inst;   // 第一次调用时构造；C++11 保证线程安全
        return inst;
    }

    void set(const std::string& key, int value) { values_[key] = value; }

    int get(const std::string& key) const {
        std::map<std::string, int>::const_iterator it = values_.find(key);
        return it == values_.end() ? -1 : it->second;
    }

    // 禁止拷贝，保证全局只有一个实例
    Configuration(const Configuration&) = delete;
    Configuration& operator=(const Configuration&) = delete;

private:
    Configuration() {
        std::cout << "Configuration 构造（整个程序只出现一次）\n";
    }
    ~Configuration() {
        std::cout << "Configuration 析构（程序结束时）\n";
    }

    std::map<std::string, int> values_;
};

int main() {
    Configuration& a = Configuration::instance();
    Configuration& b = Configuration::instance();

    std::cout << "a 的地址 = " << static_cast<void*>(&a) << "\n";
    std::cout << "b 的地址 = " << static_cast<void*>(&b) << "\n";
    std::cout << "是同一个对象吗？" << (&a == &b ? "是" : "否") << "\n";

    a.set("width", 1920);
    b.set("height", 1080);
    std::cout << "通过 a 写入，通过 b 读取：width = " << b.get("width")
              << "，height = " << a.get("height") << "\n";

    std::cout << "main 结束，静态局部对象将在程序退出时自动析构。\n";
    return 0;
}
