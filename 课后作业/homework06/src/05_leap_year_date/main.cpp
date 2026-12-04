// 进阶题 1：判断闰年 + 日期转换
// 日期转换实现两个方向：
//   1) 年月日 -> 该年的第几天
//   2) 年份 + 第几天 -> 月日
#include <iostream>
#include <string>

bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int days_in_month(int year, int month) {
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap_year(year)) {
        return 29;
    }
    return days[month - 1];
}

bool is_valid_date(int year, int month, int day) {
    if (month < 1 || month > 12 || day < 1) {
        return false;
    }
    return day <= days_in_month(year, month);
}

// 年月日 -> 这一年的第几天（1 月 1 日为第 1 天）
int day_of_year(int year, int month, int day) {
    int total = 0;
    for (int m = 1; m < month; ++m) {
        total += days_in_month(year, m);
    }
    return total + day;
}

struct Date {
    int month;
    int day;
};

// 年份 + 第几天 -> 月日
Date date_from_day_of_year(int year, int ordinal) {
    Date result{1, 1};
    int remaining = ordinal;
    for (int m = 1; m <= 12; ++m) {
        int dim = days_in_month(year, m);
        if (remaining <= dim) {
            result = Date{m, remaining};
            break;
        }
        remaining -= dim;
    }
    return result;
}

int main() {
    std::cout << "== 闰年判断 ==\n";
    for (int y : {1900, 2000, 2023, 2024, 2025}) {
        std::cout << y << (is_leap_year(y) ? " 是闰年" : " 不是闰年") << '\n';
    }

    std::cout << "\n== 日期合法性 ==\n";
    std::cout << "2024-02-29 " << (is_valid_date(2024, 2, 29) ? "合法" : "非法") << '\n';
    std::cout << "2023-02-29 " << (is_valid_date(2023, 2, 29) ? "合法" : "非法") << '\n';
    std::cout << "2024-04-31 " << (is_valid_date(2024, 4, 31) ? "合法" : "非法") << '\n';

    std::cout << "\n== 年月日 -> 第几天 ==\n";
    struct Case {
        int y, m, d;
    };
    for (Case c : {Case{2024, 1, 1}, Case{2024, 2, 29}, Case{2024, 12, 31},
                   Case{2023, 12, 31}, Case{2023, 3, 1}}) {
        std::cout << c.y << '-' << c.m << '-' << c.d << " 是当年的第 "
                  << day_of_year(c.y, c.m, c.d) << " 天\n";
    }

    std::cout << "\n== 年份 + 第几天 -> 月日 ==\n";
    for (int n : {1, 60, 61, 365, 366}) {
        Date d = date_from_day_of_year(2024, n);
        std::cout << "2024 年第 " << n << " 天 = " << d.month << " 月 " << d.day << " 日\n";
    }
    Date d2023 = date_from_day_of_year(2023, 60);
    std::cout << "2023 年第 60 天 = " << d2023.month << " 月 " << d2023.day << " 日"
              << "（平年 2 月只有 28 天）\n";
    return 0;
}
