// 进阶题 ③：把教材例 7-1 的 Rectangle 改成 private 继承后，故意展示编译错误
// 例 7-1 原本是 class Rectangle : public Point。
#include <iostream>

using namespace std;

class Point {
public:
    void initPoint(float x = 0, float y = 0) { this->x = x; this->y = y; }
    void move(float offX, float offY) { x += offX; y += offY; }
    float getX() const { return x; }
    float getY() const { return y; }
private:
    float x, y;
};

class Rectangle : private Point {          // 由 public 改为 private
public:
    void initRectangle(float x, float y, float w, float h) {
        initPoint(x, y);                   // 派生类内部仍可调用，OK
        this->w = w;
        this->h = h;
    }
    float getH() const { return h; }
    float getW() const { return w; }
private:
    float w, h;
};

int main() {
    Rectangle rect;
    rect.initRectangle(2, 3, 20, 10);      // OK：Rectangle 自己的公有成员

    rect.move(3, 2);                       // 错误：move 在派生类中变为 private
    cout << rect.getX() << ", "            // 错误：getX 变为 private
         << rect.getY() << ", "            // 错误：getY 变为 private
         << rect.getW() << ", "
         << rect.getH() << endl;

    return 0;
}
