// 基础题 ②：单继承与多继承的定义语法各一例
#include <iostream>
#include <string>

using namespace std;

// ---------- 单继承：Person -> Student ----------
class Person {
public:
    Person(const string &n = "", int a = 0) : name(n), age(a) {}
    void showPerson() const {
        cout << "Person  : " << name << ", age " << age << endl;
    }
protected:
    string name;   // 派生类可以直接使用
    int age;
};

class Student : public Person {          // 单继承语法
public:
    Student(const string &n = "", int a = 0, const string &i = "")
        : Person(n, a), id(i) {}          // 派生类构造函数调用基类构造函数
    void showStudent() const {
        // name/age 是从 Person 吸收来的 protected 成员
        cout << "Student : " << name << ", age " << age
             << ", id " << id << endl;
    }
private:
    string id;                            // 派生类新增成员
};

// ---------- 多继承：Teacher + Researcher -> TeacherResearcher ----------
class Teacher {
public:
    Teacher(const string &t = "", const string &d = "") : title(t), dept(d) {}
    void showTeacher() const {
        cout << "Teacher : " << title << ", dept " << dept << endl;
    }
protected:
    string title;
    string dept;
};

class Researcher {
public:
    Researcher(const string &f = "") : field(f) {}
    void showResearcher() const {
        cout << "Researcher: field " << field << endl;
    }
protected:
    string field;
};

class TeacherResearcher : public Teacher, public Researcher {  // 多继承语法
public:
    TeacherResearcher(const string &t, const string &d,
                      const string &f, const string &p)
        : Teacher(t, d), Researcher(f), project(p) {}
    void showAll() const {
        showTeacher();        // 来自第一个基类
        showResearcher();     // 来自第二个基类
        cout << "Project : " << project << endl;
    }
private:
    string project;
};

int main() {
    cout << "=== single inheritance ===" << endl;
    Student s("Zhang San", 20, "2025302183225");
    s.showPerson();       // 基类接口仍然可用
    s.showStudent();

    cout << "\n=== multiple inheritance ===" << endl;
    TeacherResearcher tr("Associate Professor", "Computer Science",
                         "Animal Re-ID", "Cross-species Retrieval");
    tr.showAll();

    cout << "\nsizeof(Student)=" << sizeof(Student)
         << ", sizeof(TeacherResearcher)=" << sizeof(TeacherResearcher) << endl;
    return 0;
}
