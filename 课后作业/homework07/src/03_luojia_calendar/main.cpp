// 挑战题 1：设计一个「珞珈日历」类，包含日期与节日标注
// 功能：闰年/月天数、星期几、年内第几天、日期加减、节日查询、整月打印。
#include <iomanip>
#include <iostream>
#include <string>

class LuojiaCalendar {
public:
    LuojiaCalendar(int y, int m, int d) : year(y), month(m), day(d) {}

    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }

    bool isLeap() const { return isLeapYear(year); }
    int daysInMonth() const { return monthDays(year, month); }
    int dayOfYear() const;
    int dayOfWeek() const;  // 0=周日，1=周一，…，6=周六

    LuojiaCalendar addDays(int n) const;
    std::string festival() const { return festivalOf(month, day); }

    void print() const {
        std::cout << year << '-' << std::setfill('0') << std::setw(2) << month << '-'
                  << std::setw(2) << day << std::setfill(' ');
    }

    static bool isLeapYear(int y) {
        return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    }

    static int monthDays(int y, int m) {
        static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        if (m == 2 && isLeapYear(y)) {
            return 29;
        }
        return days[m - 1];
    }

    static std::string festivalOf(int m, int d) {
        struct Event {
            int month;
            int day;
            const char* name;
        };
        static const Event events[] = {
            {1, 1, "元旦"},          {3, 15, "珞珈樱花节"}, {5, 4, "青年节"},
            {6, 20, "毕业季"},       {9, 10, "教师节"},     {10, 1, "国庆节"},
            {11, 29, "武汉大学校庆日"}, {12, 31, "跨年"}};
        for (const Event& e : events) {
            if (e.month == m && e.day == d) {
                return e.name;
            }
        }
        return "";
    }

    // 以公元 1 年 1 月 1 日为第 0 天的序号，用于计算两个日期相差的天数
    static long long serial(int y, int m, int d) {
        long long days = 0;
        for (int i = 1; i < y; ++i) {
            days += isLeapYear(i) ? 366 : 365;
        }
        for (int i = 1; i < m; ++i) {
            days += monthDays(y, i);
        }
        return days + d - 1;
    }

    long long daysUntil(const LuojiaCalendar& other) const {
        return serial(other.year, other.month, other.day) - serial(year, month, day);
    }

    // 打印某年某月的月历，节日用 * 标出
    static void printMonth(int y, int m) {
        LuojiaCalendar first(y, m, 1);
        int start = first.dayOfWeek();
        std::cout << "      " << y << " 年 " << m << " 月\n";
        std::cout << " 日  一  二  三  四  五  六\n";
        for (int i = 0; i < start; ++i) {
            std::cout << "    ";
        }
        for (int d = 1; d <= monthDays(y, m); ++d) {
            LuojiaCalendar cur(y, m, d);
            std::string mark = cur.festival().empty() ? " " : "*";
            std::cout << std::setw(2) << d << mark;
            if ((start + d) % 7 == 0) {
                std::cout << '\n';
            } else {
                std::cout << ' ';
            }
        }
        std::cout << '\n';
    }

private:
    int year;
    int month;
    int day;
};

int LuojiaCalendar::dayOfYear() const {
    int total = 0;
    for (int m = 1; m < month; ++m) {
        total += monthDays(year, m);
    }
    return total + day;
}

int LuojiaCalendar::dayOfWeek() const {
    // Zeller 公式：h=0 表示周六
    int y = year;
    int m = month;
    if (m < 3) {
        m += 12;
        --y;
    }
    int k = y % 100;
    int j = y / 100;
    int h = (day + 13 * (m + 1) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
    return (h + 6) % 7;  // 转成 0=周日
}

LuojiaCalendar LuojiaCalendar::addDays(int n) const {
    LuojiaCalendar cur = *this;
    while (n > 0) {
        ++cur.day;
        if (cur.day > monthDays(cur.year, cur.month)) {
            cur.day = 1;
            if (++cur.month > 12) {
                cur.month = 1;
                ++cur.year;
            }
        }
        --n;
    }
    while (n < 0) {
        --cur.day;
        if (cur.day < 1) {
            if (--cur.month < 1) {
                cur.month = 12;
                --cur.year;
            }
            cur.day = monthDays(cur.year, cur.month);
        }
        ++n;
    }
    return cur;
}

int main() {
    static const char* week_names[] = {"周日", "周一", "周二", "周三", "周四", "周五", "周六"};

    LuojiaCalendar today(2026, 12, 4);
    std::cout << "今天是 ";
    today.print();
    std::cout << "（" << week_names[today.dayOfWeek()] << "），"
              << "本年第 " << today.dayOfYear() << " 天，"
              << "节日：" << (today.festival().empty() ? "无" : today.festival()) << '\n';

    std::cout << "\n2026 年 12 月月历（* 为节日）：\n";
    LuojiaCalendar::printMonth(2026, 12);

    std::cout << "\n2026 年珞珈节日一览：\n";
    struct Item {
        int m, d;
    };
    for (Item it : {Item{1, 1}, Item{3, 15}, Item{5, 4}, Item{6, 20},
                    Item{9, 10}, Item{10, 1}, Item{11, 29}, Item{12, 31}}) {
        LuojiaCalendar c(2026, it.m, it.d);
        c.print();
        std::cout << "  " << week_names[c.dayOfWeek()] << "  " << c.festival() << '\n';
    }

    // 距校庆还有多少天：用日期序号差计算
    LuojiaCalendar base(2026, 9, 1);
    LuojiaCalendar anniversary(2026, 11, 29);
    std::cout << "\n从 ";
    base.print();
    std::cout << " 到 ";
    anniversary.print();
    std::cout << " 还有 " << base.daysUntil(anniversary) << " 天\n";

    // 日期加减：从 2026-09-01 加 89 天应到达校庆日
    std::cout << "2026-09-01 加 89 天：";
    base.addDays(89).print();
    std::cout << "\n2026-01-01 减 1 天：";
    LuojiaCalendar(2026, 1, 1).addDays(-1).print();
    std::cout << "\n闰年测试：2024 " << (LuojiaCalendar::isLeapYear(2024) ? "闰年" : "平年")
              << "，2026 " << (LuojiaCalendar::isLeapYear(2026) ? "闰年" : "平年") << '\n';
    return 0;
}
