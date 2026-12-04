#ifndef SHAPE_H
#define SHAPE_H

#include <string>

// 基类：形状。name 与 area 设计为 protected：
// - 派生类在构造和修改尺寸时必须直接维护它们；
// - 类外只能通过 getName()/getArea()/print() 只读访问，不能随意改写。
class Shape {
public:
    Shape(const std::string &name, double area = 0.0);
    void print() const;

    std::string getName() const { return name; }
    double getArea() const { return area; }

protected:
    std::string name;   // 形状名称
    double area;        // 面积，由派生类按公式维护
};

#endif
