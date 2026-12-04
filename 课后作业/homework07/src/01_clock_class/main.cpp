// 必做题 2、3：Clock 类的完整声明与 myClock 对象的使用
// 数据成员私有，对外只暴露 setTime / showTime / tick 接口。
#include <iomanip>
#include <iostream>

class Clock {
public:
    // 构造函数：默认 0 时 0 分 0 秒，非法参数回退到 0
    Clock(int h = 0, int m = 0, int s = 0);
    void setTime(int h, int m, int s);
    void showTime() const;
    void tick();  // 秒数加一，满 60 进位

private:
    int hour;
    int minute;
    int second;
    static bool valid(int h, int m, int s) {
        return h >= 0 && h < 24 && m >= 0 && m < 60 && s >= 0 && s < 60;
    }
};

Clock::Clock(int h, int m, int s) {
    if (valid(h, m, s)) {
        hour = h;
        minute = m;
        second = s;
    } else {
        std::cout << "构造参数非法，已置为 00:00:00\n";
        hour = minute = second = 0;
    }
}

void Clock::setTime(int h, int m, int s) {
    if (!valid(h, m, s)) {
        std::cout << "setTime(" << h << ',' << m << ',' << s << ") 非法，忽略\n";
        return;
    }
    hour = h;
    minute = m;
    second = s;
}

void Clock::showTime() const {
    std::cout << std::setfill('0') << std::setw(2) << hour << ':'
              << std::setw(2) << minute << ':' << std::setw(2) << second
              << std::setfill(' ') << '\n';
}

void Clock::tick() {
    if (++second == 60) {
        second = 0;
        if (++minute == 60) {
            minute = 0;
            hour = (hour + 1) % 24;
        }
    }
}

int main() {
    // 题目要求的对象声明：类名 对象名(实参);
    Clock myClock(8, 30, 0);
    std::cout << "myClock 初始时间：";
    myClock.showTime();

    myClock.setTime(23, 59, 58);
    std::cout << "setTime(23,59,58) 后：";
    myClock.showTime();
    for (int i = 0; i < 3; ++i) {
        myClock.tick();
        std::cout << "tick 第 " << i + 1 << " 次：";
        myClock.showTime();
    }

    Clock defaultClock;  // 默认构造
    std::cout << "defaultClock：";
    defaultClock.showTime();

    std::cout << "非法 setTime(25,0,0) 的测试：\n";
    defaultClock.setTime(25, 0, 0);
    std::cout << "仍为：";
    defaultClock.showTime();
    return 0;
}
