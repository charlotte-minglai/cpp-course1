// Fig. 7.22: GradeBook.h
// Definition of class GradeBook that uses a
// two-dimensional array to store test grades.
// Member functions are defined in GradeBook.cpp
#ifndef GRADEBOOK_H
#define GRADEBOOK_H

#include <string> // program uses C++ Standard Library string class

class GradeBook
{
public:
    // constants
    static const int students = 10; // number of students
    static const int tests = 3;     // number of tests

    // constructor initializes course name and array of grades
    GradeBook(std::string name, const int gradesArray[][tests]);

    void setCourseName(std::string name); // set the course name
    std::string getCourseName() const;    // retrieve the course name
    void displayMessage() const;          // display a welcome message
    void processGrades() const;           // perform various operations
    int getMinimum() const;               // find the minimum grade
    int getMaximum() const;               // find the maximum grade
    double getAverage(const int setOfGrades[], const int grades) const;
    void outputBarChart() const;          // output grade distribution
    void outputGrades() const;            // output the contents of grades

private:
    std::string courseName;               // course name for this grade book
    int grades[students][tests];          // two-dimensional array of grades
}; // end class GradeBook

#endif // GRADEBOOK_H
