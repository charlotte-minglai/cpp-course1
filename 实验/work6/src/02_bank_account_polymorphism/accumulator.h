// 例8-8：按日累加器类头文件（与例7-10相同）
#ifndef ACCUMULATOR_H
#define ACCUMULATOR_H

#include "date.h"

// 将某个数值按日累加
class Accumulator
{
private:
    Date lastDate; // 上次变更数值的日期
    double value;  // 数值的当前值
    double sum;    // 数值按日累加之和

public:
    // 构造函数：date 为起始日期，value 为起始数值
    Accumulator(const Date &date, double value)
        : lastDate(date), value(value), sum(0) {}

    // 获得到指定日期为止的累加值
    double getSum(const Date &date) const
    {
        return sum + value * (date - lastDate);
    }

    // 在 date 这一天把数值改为 newValue
    void change(const Date &date, double newValue)
    {
        sum = getSum(date);
        lastDate = date;
        value = newValue;
    }

    // 在 date 这一天把累加器清零，并把数值改为 newValue
    void reset(const Date &date, double newValue)
    {
        lastDate = date;
        value = newValue;
        sum = 0;
    }
};

#endif // ACCUMULATOR_H
