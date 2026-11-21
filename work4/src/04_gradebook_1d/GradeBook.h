// Fig. 7.15: GradeBook.h
// Definition of class GradeBook that uses an array to store test grades.
// Member functions are defined in GradeBook.cpp
#ifndef GRADEBOOK_H
#define GRADEBOOK_H

#include <string> // program uses C++ Standard Library string class

class GradeBook
{
public:
    // constant -- number of students who took the test
    static const int students = 10; // note public data

    // constructor initializes course name and array of grades
    GradeBook(std::string name, const int gradesArray[]);

    void setCourseName(std::string name); // set the course name
    std::string getCourseName() const;    // retrieve the course name
    void displayMessage() const;          // display a welcome message
    void processGrades() const;           // perform operations on the grade data
    int getMinimum() const;               // find the minimum grade for the test
    int getMaximum() const;               // find the maximum grade for the test
    double getAverage() const;            // determine the average grade
    void outputBarChart() const;          // output bar chart of grade distribution
    void outputGrades() const;            // output the contents of the grades array

private:
    std::string courseName;      // course name for this grade book
    int grades[students];        // array of student grades
}; // end class GradeBook

#endif // GRADEBOOK_H
