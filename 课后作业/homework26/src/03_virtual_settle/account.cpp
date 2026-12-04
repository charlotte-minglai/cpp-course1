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

double Account::annualRate_ = 0.016;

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
    double b = getBalance();  // 虚函数：基金账户返回份额×净值
    return b >= 0.0 ? 0.0 : -b;
}

void Account::settle() {
    addRecord("普通账户结算：无特殊规则");
}

void Account::printStatus() const {
    std::ios::fmtflags oldFlags = std::cout.flags();
    std::streamsize oldPrecision = std::cout.precision();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << kind() << " " << id_ << "，余额 " << getBalance() << "，欠款 " << getDebt();
    std::cout.flags(oldFlags);
    std::cout.precision(oldPrecision);
    std::cout << '\n';
}

void Account::printRecord() const {
    std::cout << "  " << kind() << " " << id_ << " 流水：";
    for (std::size_t i = 0; i < record_.size(); ++i) {
        if (i != 0) {
            std::cout << " | ";
        }
        std::cout << record_[i];
    }
    std::cout << '\n';
}

SavingsAccount::SavingsAccount(const std::string& id, double balance)
    : Account(id, balance) {}

void SavingsAccount::settle() {
    double principal = balance_;
    double interest = principal > 0.0 ? principal * annualRate_ : 0.0;
    balance_ += interest;
    addRecord("储蓄结息：" + money(principal) + " × 1.60% = " + money(interest) +
              "，余额 " + money(balance_));
}

CreditAccount::CreditAccount(const std::string& id, double balance, double creditLimit)
    : Account(id, balance), creditLimit_(creditLimit) {
    if (creditLimit_ < 0.0) {
        throw std::invalid_argument("信用额度不能为负");
    }
}

void CreditAccount::settle() {
    if (balance_ < 0.0) {
        double oldDebt = -balance_;
        double fee = oldDebt * 0.0005;
        balance_ -= fee;
        addRecord("信用结息：欠款 " + money(oldDebt) + " × 0.05% = " + money(fee) +
                  "，余额 " + money(balance_));
    } else {
        addRecord("信用结息：无欠款，不计息");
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
    addRecord("基金申购：投入 " + money(amount) + "，手续费 " + money(fee) + "，份额 " +
              money(units_) + "，净值 " + money(nav_));
}

void FundAccount::settle() {
    double oldValue = units_ * nav_;
    nav_ *= (1.0 + kDailyGrowth);
    balance_ = units_ * nav_;
    addRecord("基金结算：净值 " + money(nav_) + "，市值 " + money(balance_) + "（变动 " +
              money(balance_ - oldValue) + "）");
}
