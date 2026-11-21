// Fig. 8.10: fig08_10.cpp
// Attempting to modify data through a nonconstant pointer to constant data.
// The original textbook program tried *xPtr = 100 and could not compile.
// This corrected version only reads through the pointer to const int.
#include <iostream>
using namespace std;

void f(const int *); // prototype

int main()
{
    int y = 50;
    f(&y); // f cannot modify y through its pointer-to-const parameter
    cout << "y after calling f: " << y << endl;
    return 0;
} // end main

void f(const int *xPtr)
{
    cout << "Value pointed to by xPtr: " << *xPtr << endl;
    // *xPtr = 100; // error: cannot modify a const object
} // end function f
