// Cat 类：numOfCats 统计存活对象数，getNumOfCats 静态函数读取
#include <iostream>
#include <string>
#include <utility>

class Cat {
private:
    static int numOfCats;       // 静态数据成员：所有 Cat 共享
    std::string name;

public:
    explicit Cat(std::string n) : name(std::move(n)) {
        ++numOfCats;
        std::cout << "出生：" << name << "，当前猫数 = " << numOfCats << "\n";
    }

    Cat(const Cat& other) : name(other.name) {
        ++numOfCats;            // 拷贝也产生一个新对象
        std::cout << "拷贝出生：" << name << "，当前猫数 = " << numOfCats << "\n";
    }

    ~Cat() {
        --numOfCats;
        std::cout << "离开：" << name << "，当前猫数 = " << numOfCats << "\n";
    }

    static int getNumOfCats() { return numOfCats; }
    const std::string& getName() const { return name; }
};

int Cat::numOfCats = 0;

int main() {
    std::cout << "程序开始，猫数 = " << Cat::getNumOfCats() << "\n";

    Cat a("Mimi");
    {
        Cat b("Tom");
        Cat c = b;              // 拷贝构造，多一只猫
        std::cout << "块内猫数 = " << Cat::getNumOfCats() << "\n";
        std::cout << "通过对象调用静态函数：a.getNumOfCats() = "
                  << a.getNumOfCats() << "\n";
    }
    std::cout << "离开块后猫数 = " << Cat::getNumOfCats() << "\n";

    Cat* p = new Cat("Lily");
    std::cout << "new 之后猫数 = " << Cat::getNumOfCats() << "\n";
    delete p;
    std::cout << "delete 之后猫数 = " << Cat::getNumOfCats() << "\n";

    std::cout << "main 结束前猫数 = " << Cat::getNumOfCats() << "\n";
    return 0;
}
