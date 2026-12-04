#ifndef STUDENTCARD_H
#define STUDENTCARD_H

#include "Card.h"

// 派生类：学生卡，在 Card 基础上增加学校与折扣
class StudentCard : public Card {
public:
    StudentCard(const std::string &no, const std::string &owner, double balance,
                const std::string &school, double discount);

    void show() const;                 // 隐藏 Card::show
    bool pay(double amount);           // 按折扣消费
    void setDiscount(double d);

private:
    std::string school;
    double discount;                   // 0.8 表示八折
};

#endif
