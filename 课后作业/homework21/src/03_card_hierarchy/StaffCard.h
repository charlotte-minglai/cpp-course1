#ifndef STAFFCARD_H
#define STAFFCARD_H

#include "Card.h"

// 派生类：教工卡，在 Card 基础上增加部门与月度补贴
class StaffCard : public Card {
public:
    StaffCard(const std::string &no, const std::string &owner, double balance,
              const std::string &department, double subsidy);

    void show() const;                 // 隐藏 Card::show
    void grantSubsidy();               // 发放一次补贴

private:
    std::string department;
    double subsidy;
};

#endif
