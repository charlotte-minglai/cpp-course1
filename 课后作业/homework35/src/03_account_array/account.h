#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

class Account {
public:
    Account(const std::string& id, const std::string& owner, double balance);
    ~Account();

    // 账户对象由容器外的 new/delete 管理，禁止拷贝，避免同一账户出现两份
    Account(const Account&) = delete;
    Account& operator=(const Account&) = delete;

    const std::string& id() const { return id_; }
    const std::string& owner() const { return owner_; }
    double balance() const { return balance_; }

    void deposit(double amount) { balance_ += amount; }
    bool withdraw(double amount);

    void display() const;

    // 当前仍然存活的 Account 对象个数，用于检查 delete 是否彻底
    static int liveCount() { return liveCount_; }

private:
    std::string id_;
    std::string owner_;
    double balance_;
    static int liveCount_;
};

#endif // ACCOUNT_H
