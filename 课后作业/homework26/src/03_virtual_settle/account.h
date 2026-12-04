#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>

// 第 8 章预习版：把 settle 设计成虚函数，用基类指针统一调用不同账户的结算规则。
class Account {
protected:
    std::string id_;
    double balance_;
    std::vector<std::string> record_;
    static double annualRate_;

    void addRecord(const std::string& text);

public:
    Account(const std::string& id, double balance);
    virtual ~Account() = default;

    const std::string& id() const { return id_; }
    virtual double getBalance() const { return balance_; }
    double getDebt() const;                  // 内部调用虚函数 getBalance

    static double annualRate() { return annualRate_; }

    virtual void settle();                   // 基类默认规则
    virtual const char* kind() const { return "普通账户"; }

    void printStatus() const;
    void printRecord() const;
};

class SavingsAccount : public Account {
public:
    SavingsAccount(const std::string& id, double balance);
    void settle() override;                  // 按 1.6% 结息
    const char* kind() const override { return "储蓄账户"; }
};

class CreditAccount : public Account {
private:
    double creditLimit_;

public:
    CreditAccount(const std::string& id, double balance, double creditLimit);
    void settle() override;                  // 欠款按月 0.05% 计息
    const char* kind() const override { return "信用账户"; }
    double creditLimit() const { return creditLimit_; }
};

class FundAccount : public Account {
private:
    double units_;
    double nav_;

public:
    static constexpr double kSubscriptionFee = 0.015;
    static constexpr double kRedemptionFee = 0.005;
    static constexpr double kDailyGrowth = 0.02;

    FundAccount(const std::string& id, double amount, double nav);
    void settle() override;                  // 净值每日增长 2%
    double getBalance() const override { return units_ * nav_; }
    const char* kind() const override { return "基金账户"; }

    double units() const { return units_; }
    double nav() const { return nav_; }
};

#endif
