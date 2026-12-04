// 挑战题 9：把“日期”抽象为 Date 类型，替代原来的 int date。
#ifndef DATE_H_
#define DATE_H_

#include <string>

class Date {
public:
    Date(int year = 1970, int month = 1, int day = 1);

    int year() const { return year_; }
    int month() const { return month_; }
    int day() const { return day_; }
    bool isLeapYear() const { return isLeap(year_); }
    int daysInMonth() const { return daysInMonth(year_, month_); }

    long long serial() const;                 // 距 1970-01-01 的天数
    int operator-(const Date& other) const;   // 两个日期相差的天数
    Date addDays(int days) const;             // 返回若干天后的日期
    bool operator<(const Date& other) const { return serial() < other.serial(); }
    bool operator==(const Date& other) const { return serial() == other.serial(); }
    std::string toString() const;             // 格式 YYYY-MM-DD

private:
    static bool isLeap(int year);
    static int daysInMonth(int year, int month);

    int year_;
    int month_;
    int day_;
};

#endif // DATE_H_
