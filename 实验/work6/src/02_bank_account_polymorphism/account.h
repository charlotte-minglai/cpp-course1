// 例8-8：抽象账户类头文件
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

#include "accumulator.h"
#include "date.h"

// 账户基类：deposit、withdraw、settle 都是纯虚函数，
// 因此 Account 是抽象类，只能通过指针或引用使用派生类对象
class Account
{
private:
    std::string id;        // 帐号
    double balance;        // 余额
    static double total;   // 所有账户的总金额

protected:
    // 供派生类调用的构造函数
    Account(const Date &date, const std::string &id);
    // 记录一笔帐，date 为日期，amount 为金额，desc 为说明
    void record(const Date &date, double amount, const std::string &desc);
    // 报告错误信息
    void error(const std::string &msg) const;

public:
    const std::string &getId() const { return id; }
    double getBalance() const { return balance; }
    static double getTotal() { return total; }

    // 存入现金
    virtual void deposit(const Date &date, double amount,
                         const std::string &desc) = 0;
    // 取出现金
    virtual void withdraw(const Date &date, double amount,
                          const std::string &desc) = 0;
    // 结算（计算利息、年费等），每月结算一次
    virtual void settle(const Date &date) = 0;
    // 显示账户信息
    virtual void show() const;

    virtual ~Account() {}
};

#endif // ACCOUNT_H
