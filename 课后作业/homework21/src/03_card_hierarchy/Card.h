#ifndef CARD_H
#define CARD_H

#include <string>

// 基类：校园一卡通
class Card {
public:
    Card(const std::string &no, const std::string &owner, double balance = 0.0);

    void show() const;                    // 输出卡的基本信息
    bool consume(double amount);          // 消费，余额不足返回 false
    void recharge(double amount);         // 充值

    std::string getNo() const { return cardNo; }
    std::string getOwner() const { return owner; }
    double getBalance() const { return balance; }

protected:
    std::string cardNo;   // 卡号
    std::string owner;    // 持卡人
    double balance;       // 余额
};

#endif
