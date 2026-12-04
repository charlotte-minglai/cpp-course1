#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>

// 银行账户基类：保存账号、余额和流水，提供存取款、欠款和结息等公共操作。
class Account {
protected:
    std::string id_;
    double balance_;
    std::vector<std::string> record_;   // 交易/结算流水，派生类也需要追加
    static double annualRate_;          // 年利率，本题取 1.6%

    void addRecord(const std::string& text);

public:
    Account(const std::string& id, double balance);
    ~Account() = default;

    const std::string& id() const { return id_; }
    double getBalance() const { return balance_; }
    double getDebt() const;             // 余额 >= 0 时返回 0，否则返回欠款额

    static double annualRate() { return annualRate_; }

    void deposit(double amount);
    bool withdraw(double amount);
    void settle();                      // 例 7-10 阶段：非虚函数，按活期利率结息

    void printStatus() const;
    void printRecord() const;
};

// 储蓄账户：在基类之上增加“最低留存余额”规则，防止把账户取空。
class SavingsAccount : public Account {
private:
    double minBalance_;

public:
    explicit SavingsAccount(const std::string& id, double balance, double minBalance = 100.0);
    bool withdraw(double amount);       // 同名函数隐藏基类版本
};

// 信用账户：允许在额度内透支，欠款按月收取透支利息。
class CreditAccount : public Account {
private:
    double creditLimit_;

public:
    CreditAccount(const std::string& id, double balance, double creditLimit);
    bool withdraw(double amount);
    void settle();                      // 隐藏基类的结息规则
    double creditLimit() const { return creditLimit_; }
};

// 基金账户：按“金额 → 份额”的方式持有基金，净值每日变动。
// 规则由本题自行设计：申购费 1.5%，赎回费 0.5%，每日净值增长 2%。
class FundAccount : public Account {
private:
    double units_;                      // 持有份额
    double nav_;                        // 单位净值

public:
    static constexpr double kSubscriptionFee = 0.015;
    static constexpr double kRedemptionFee = 0.005;
    static constexpr double kDailyGrowth = 0.02;

    FundAccount(const std::string& id, double amount, double nav);

    void deposit(double amount);        // 隐藏基类：按净值申购份额
    bool withdraw(double amount);       // 隐藏基类：按净值赎回
    void settle();                      // 隐藏基类：净值增长

    double units() const { return units_; }
    double nav() const { return nav_; }
    double marketValue() const { return units_ * nav_; }
};

#endif
