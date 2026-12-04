// 故意把静态成员函数声明为 const，用于观察编译错误。
// 本目录不参与正常编译。
class Timer {
public:
    static int now() const {   // 错误：静态成员函数没有 this，不能加 const
        return 0;
    }
};

int main() {
    return Timer::now();
}
