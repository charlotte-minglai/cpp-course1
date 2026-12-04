// Date 的实现：闰年、月份天数、序列号、日期加减。
#include "date.h"

#include <cstdlib>

Date::Date(int year, int month, int day)
    : year_(year), month_(month), day_(day) {}

bool Date::isLeap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int Date::daysInMonth(int year, int month) {
    static const int days[12] = {31, 28, 31, 30, 31, 30,
                                 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeap(year)) return 29;
    return days[month - 1];
}

long long Date::serial() const {
    long long total = 0;
    for (int y = 1970; y < year_; ++y) {
        total += isLeap(y) ? 366 : 365;
    }
    for (int m = 1; m < month_; ++m) {
        total += daysInMonth(year_, m);
    }
    return total + day_ - 1;
}

int Date::operator-(const Date& other) const {
    return static_cast<int>(serial() - other.serial());
}

Date Date::addDays(int days) const {
    Date result = *this;
    int step = days >= 0 ? 1 : -1;
    int count = std::abs(days);
    for (int i = 0; i < count; ++i) {
        result.day_ += step;
        if (step > 0 && result.day_ > result.daysInMonth()) {
            result.day_ = 1;
            ++result.month_;
            if (result.month_ > 12) {
                result.month_ = 1;
                ++result.year_;
            }
        } else if (step < 0 && result.day_ < 1) {
            --result.month_;
            if (result.month_ < 1) {
                result.month_ = 12;
                --result.year_;
            }
            result.day_ = result.daysInMonth();
        }
    }
    return result;
}

std::string Date::toString() const {
    std::string y = std::to_string(year_);
    std::string m = (month_ < 10 ? "0" : "") + std::to_string(month_);
    std::string d = (day_ < 10 ? "0" : "") + std::to_string(day_);
    return y + "-" + m + "-" + d;
}
