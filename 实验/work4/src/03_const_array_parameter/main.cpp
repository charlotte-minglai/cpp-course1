// Fig. 7.14: fig07_14.cpp
// Demonstrating the const type qualifier.
// The original program tried to modify the elements of a const array and
// could not compile; this corrected version only reads the array, which is
// exactly what the "principle of least privilege" asks for.
#include <iostream>
using namespace std;

void printArray(const int[], int); // function prototype

int main()
{
    int a[] = {10, 20, 30};

    // a const parameter promises not to modify the caller's array
    printArray(a, 3);
    cout << "In main: " << a[0] << ' ' << a[1] << ' ' << a[2] << '\n';
    return 0;
} // end main

// In function printArray, "b" is a pointer to const int:
// the elements can be read but not modified.
void printArray(const int b[], int size)
{
    cout << "In printArray: ";
    for (int i = 0; i < size; i++)
        cout << b[i] << ' ';
    cout << '\n';

    // b[0] /= 2; // compilation error: assignment of read-only location
} // end function printArray
