// 故意在类外定义静态数据成员时加 static，用于观察编译错误。
// 本目录不参与正常编译。
struct Point {
    static int count;
};

static int Point::count = 0;   // 错误：类外定义不能再写 static

int main() {
    return Point::count;
}
