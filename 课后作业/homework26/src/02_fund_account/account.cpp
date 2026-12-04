#include "account.h"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

std::string money(double v) {
    std::ostringstream os;
    os << std::fixed << std::setprecision(2) << v;
    return os.str();
}

}  // namespace

double Account::annualRate_ = 0.016;  // 1.6%

Account::Account(const std::string& id, double balance)
    : id_(id), balance_(balance) {
    if (id_.empty()) {
        throw std::invalid_argument("账号不能为空");
    }
    addRecord("开户，初始余额 " + money(balance_));
}

void Account::addRecord(const std::string& text) {
    record_.push_back(text);
}

double Account::getDebt() const {
    return balance_ >= 0.0 ? 0.0 : -balance_;
}

void Account::deposit(double amount) {
    if (amount <= 0.0) {
        throw std::invalid_argument("存款金额必须为正");
    }
    balance_ += amount;
    addRecord("存款 +" + money(amount) + "，余额 " + money(balance_));
}

bool Account::withdraw(double amount) {
    if (amount <= 0.0 || amount > balance_) {
        addRecord("取款 " + money(amount) + " 失败：余额不足");
        return false;
    }
    balance_ -= amount;
    addRecord("取款 -" + money(amount) + "，余额 " + money(balance_));
    return true;
}

void Account::settle() {
    if (balance_ > 0.0) {
        double interest = balance_ * annualRate_;
        balance_ += interest;
        addRecord("结息：本金 " + money(balance_ - interest) + " × 年利率 1.60% = " + money(interest) +
                  "，余额 " + money(balance_));
    } else {
        addRecord("结息：余额不为正，不计息");
    }
}

void Account::printStatus() const {
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "账号 " << id_ << "，余额 " << balance_ << "，欠款 " << getDebt() << '\n';
    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
}

void Account::printRecord() const {
    std::cout << "流水：" << '\n';
    for (std::size_t i = 0; i < record_.size(); ++i) {
        std::cout << "  [" << (i + 1) << "] " << record_[i] << '\n';
    }
}

SavingsAccount::SavingsAccount(const std::string& id, double balance, double minBalance)
    : Account(id, balance), minBalance_(minBalance) {
    if (minBalance_ < 0.0) {
        throw std::invalid_argument("最低留存余额不能为负");
    }
}

bool SavingsAccount::withdraw(double amount) {
    if (amount <= 0.0 || balance_ - amount < minBalance_) {
        addRecord("储蓄账户取款 " + money(amount) + " 失败：需保留最低余额 " + money(minBalance_));
        return false;
    }
    return Account::withdraw(amount);
}

CreditAccount::CreditAccount(const std::string& id, double balance, double creditLimit)
    : Account(id, balance), creditLimit_(creditLimit) {
    if (creditLimit_ < 0.0) {
        throw std::invalid_argument("信用额度不能为负");
    }
}

bool CreditAccount::withdraw(double amount) {
    if (amount <= 0.0 || balance_ - amount < -creditLimit_) {
        addRecord("信用账户取款 " + money(amount) + " 失败：超出信用额度 " + money(creditLimit_));
        return false;
    }
    balance_ -= amount;
    addRecord("信用账户取款 -" + money(amount) + "，余额 " + money(balance_));
    return true;
}

void CreditAccount::settle() {
    if (balance_ < 0.0) {
        double fee = -balance_ * 0.0005;  // 月透支利率 0.05%
        balance_ -= fee;
        addRecord("透支结息：欠款 " + money(-balance_ - fee) + " × 0.05% = " + money(fee) +
                  "，余额 " + money(balance_));
    } else {
        addRecord("信用账户结息：无欠款，不计透支利息");
    }
}

FundAccount::FundAccount(const std::string& id, double amount, double nav)
    : Account(id, amount), units_(0.0), nav_(nav) {
    if (amount <= 0.0 || nav <= 0.0) {
        throw std::invalid_argument("申购金额和净值必须为正");
    }
    double fee = amount * kSubscriptionFee;
    units_ = (amount - fee) / nav_;
    balance_ = units_ * nav_;
    addRecord("基金申购：投入 " + money(amount) + "，申购费率 1.50%，手续费 " + money(fee) +
              "，确认份额 " + money(units_));
}

void FundAccount::deposit(double amount) {
    if (amount <= 0.0) {
        throw std::invalid_argument("申购金额必须为正");
    }
    double fee = amount * kSubscriptionFee;
    double newUnits = (amount - fee) / nav_;
    units_ += newUnits;
    balance_ = units_ * nav_;
    addRecord("基金申购：投入 " + money(amount) + "，手续费 " + money(fee) + "，增加份额 " +
              money(newUnits) + "，总份额 " + money(units_));
}

bool FundAccount::withdraw(double amount) {
    if (amount <= 0.0 || amount > balance_) {
        addRecord("基金赎回 " + money(amount) + " 失败：超过当前市值 " + money(balance_));
        return false;
    }
    double fee = amount * kRedemptionFee;
    units_ -= amount / nav_;
    balance_ = units_ * nav_;
    addRecord("基金赎回：" + money(amount) + "，赎回费率 0.50%，手续费 " + money(fee) +
              "，实得 " + money(amount - fee) + "，剩余市值 " + money(balance_));
    return true;
}

void FundAccount::settle() {
    double oldValue = balance_;
    nav_ *= (1.0 + kDailyGrowth);
    balance_ = units_ * nav_;
    addRecord("基金净值更新：净值 " + money(nav_) + "，市值 " + money(balance_) + "（变动 " +
              money(balance_ - oldValue) + "）");
}
