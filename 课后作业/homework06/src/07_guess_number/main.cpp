// 进阶题 3：猜数字游戏
// 固定答案 42，最多猜 10 次；从标准输入读取猜测，提示“太大/太小”。
// 为避免无限交互，输入结束或超过 10 次即结束并公布答案。
#include <iostream>

int main() {
    const int secret = 42;
    const int max_tries = 10;
    int guess = 0;
    int tries = 0;

    std::cout << "我想好了一个 1~100 的整数，你有 " << max_tries << " 次机会。\n";
    while (tries < max_tries && (std::cin >> guess)) {
        ++tries;
        if (guess < 1 || guess > 100) {
            std::cout << "第 " << tries << " 次：" << guess << " 超出 1~100，请重新输入。\n";
            continue;
        }
        if (guess == secret) {
            std::cout << "第 " << tries << " 次：猜对了！答案就是 " << secret << "。\n";
            return 0;
        }
        if (guess < secret) {
            std::cout << "第 " << tries << " 次：" << guess << " 太小了。\n";
        } else {
            std::cout << "第 " << tries << " 次：" << guess << " 太大了。\n";
        }
    }

    if (tries >= max_tries) {
        std::cout << "已经用满 " << max_tries << " 次机会，";
    } else {
        std::cout << "输入结束，";
    }
    std::cout << "答案是 " << secret << "。\n";
    return 0;
}
