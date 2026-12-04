#ifndef POINT_H
#define POINT_H

class Point {
public:
    Point(int x = 0, int y = 0);
    Point(const Point& other);
    ~Point();

    int getX() const;
    int getY() const;
    void setX(int x);
    void setY(int y);

    static int alive();

private:
    int x_;
    int y_;
    static int alive_;
};

#endif
