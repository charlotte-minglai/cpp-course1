// SavingAccount：把第 5 章 5 节知识落在具体行上（行号见 README 对照表）
#include <iostream>
#include <string>

const double kInterestRate = 0.015;      // [5.1-A] 文件作用域，整个文件可见

namespace bank {                         // [5.1-B] 命名空间作用域

class SavingAccount {
private:
    static int count_;                   // [5.3-A] 静态数据成员：类内声明
    static double totalBalance_;         // [5.3-B] 所有账户共享总额
    const int id_;                       // [5.5-A] 常数据成员：只能初始化，不能赋值
    double balance_;
    mutable int queryCount_;             // [5.5-B] mutable：const 查询函数中可自增

    static int nextId();                 // [5.3-C] 静态成员函数：不依赖具体对象

public:
    explicit SavingAccount(double init); // [5.2-A] 构造函数：对象生存期开始
    ~SavingAccount();                    // [5.2-B] 析构函数：对象生存期结束
    double balance() const;              // [5.5-C] 常成员函数：只读
    void deposit(double amount);         // [5.5-D] 普通成员函数：可修改余额
    int id() const { return id_; }
    int queryCount() const { return queryCount_; }

    static int count() { return count_; }              // [5.3-D] 静态成员函数
    static double totalBalance() { return totalBalance_; }

    friend void audit(const SavingAccount& a);         // [5.4-A] 友元函数
    friend class BankInspector;                        // [5.4-B] 友元类
};

int SavingAccount::count_ = 0;               // [5.3-E] 类外定义并初始化，不加 static
double SavingAccount::totalBalance_ = 0.0;   // [5.3-F] 类外定义并初始化

int SavingAccount::nextId() {
    static int seq = 1000;                   // [5.2-C] 静态局部变量：只初始化一次
    return ++seq;
}

SavingAccount::SavingAccount(double init)
    : id_(nextId()), balance_(init), queryCount_(0) {   // [5.5-E] 常成员用初始化列表
    ++count_;
    totalBalance_ += init;
    std::cout << "开户 #" << id_ << "，余额 " << balance_ << "\n";
}

SavingAccount::~SavingAccount() {
    --count_;
    totalBalance_ -= balance_;
    std::cout << "销户 #" << id_ << "，余额 " << balance_ << "\n";
}

double SavingAccount::balance() const {
    ++queryCount_;                           // [5.5-F] mutable 成员允许在 const 函数中修改
    return balance_;
}

void SavingAccount::deposit(double amount) {
    {                                        // [5.1-C] 块作用域：oldBalance 离开块即销毁
        double oldBalance = balance_;
        balance_ += amount;
        totalBalance_ += amount;
        std::cout << "存款 #" << id_ << "：" << oldBalance << " -> " << balance_ << "\n";
    }
}

void audit(const SavingAccount& a) {          // [5.4-C] 友元函数可读私有成员
    double interest = a.balance_ * kInterestRate;   // [5.1-A] 使用文件作用域常量
    std::cout << "审计（友元函数）：账户 #" << a.id_ << " 余额 " << a.balance_
              << "，预计年息 " << interest << "\n";
}

class BankInspector {                         // [5.4-D] 友元类
public:
    static void report() {
        std::cout << "巡检（友元类）：账户数 " << SavingAccount::count_
                  << "，总余额 " << SavingAccount::totalBalance_ << "\n";
    }
};

}  // namespace bank

int main() {
    using bank::SavingAccount;

    std::cout << "初始账户数 = " << SavingAccount::count() << "\n";

    SavingAccount a1(1000.0);
    SavingAccount a2(500.0);
    a1.deposit(200.0);

    {
        SavingAccount a3(300.0);             // [5.2-D] 块内对象，离开块即析构
        std::cout << "块内账户数 = " << SavingAccount::count() << "\n";
        audit(a3);
    }
    std::cout << "离开块后账户数 = " << SavingAccount::count() << "\n";

    const SavingAccount fixed(800.0);        // [5.5-G] 常对象
    std::cout << "常对象查询余额 = " << fixed.balance()
              << "，查询次数 = " << fixed.queryCount() << "\n";
    std::cout << "常对象再次查询 = " << fixed.balance()
              << "，查询次数 = " << fixed.queryCount() << "\n";
    // fixed.deposit(1.0);  // 编译错误：常对象不能调用非 const 成员函数

    audit(a1);
    bank::BankInspector::report();

    std::cout << "main 结束前账户数 = " << SavingAccount::count() << "\n";
    return 0;
}
