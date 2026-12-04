#include "Shape.h"

#include <iomanip>
#include <iostream>

using namespace std;

Shape::Shape(const string &name, double area) : name(name), area(area) {}

void Shape::print() const {
    cout << name << ": area = " << fixed << setprecision(2) << area << endl;
}
