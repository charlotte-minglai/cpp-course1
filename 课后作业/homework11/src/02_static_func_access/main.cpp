// 静态成员函数能访问哪些成员
#include <iostream>

class Account {
private:
    static int total;          // 静态数据成员
    int balance;               // 普通数据成员，每个对象各一份

public:
    explicit Account(int b) : balance(b) { total += b; }

    // 静态成员函数：可以直接访问静态数据成员、调用其他静态成员函数
    static int getTotal() { return total; }
    static int average(int n) { return n == 0 ? 0 : getTotal() / n; }

    // 静态成员函数没有 this，不能直接写 balance；
    // 但可以通过“对象参数”访问普通成员
    static int balanceOf(const Account& a) { return a.balance; }

    // 普通成员函数既能访问普通成员，也能访问静态成员
    int getBalance() const { return balance; }
    int getTotalFromObject() const { return total; }
};

int Account::total = 0;

int main() {
    Account a(100);
    Account b(200);

    std::cout << "静态函数读静态成员：Account::getTotal() = " << Account::getTotal() << "\n";
    std::cout << "静态函数调用静态函数：average(2) = " << Account::average(2) << "\n";
    std::cout << "静态函数借对象参数读普通成员：balanceOf(a) = "
              << Account::balanceOf(a) << "，balanceOf(b) = "
              << Account::balanceOf(b) << "\n";
    std::cout << "普通函数读普通成员：a.getBalance() = " << a.getBalance() << "\n";
    std::cout << "普通函数读静态成员：a.getTotalFromObject() = "
              << a.getTotalFromObject() << "\n";

    std::cout << "结论：静态成员函数只能直接访问静态成员；要访问普通成员，"
                 "必须通过对象/指针/引用参数，因为它没有 this。\n";
    return 0;
}
