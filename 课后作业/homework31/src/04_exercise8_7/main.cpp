// 习题 8-7：公司雇员工资管理（虚基类 + 同名覆盖 + 运行时多态）
//
// 类层次：
//              employee（虚基类）
//             /       |        |
//       manager   technician  salesman
//          |          |          |
//   developermanager        salesmanager
//
// employee 保存姓名、职工号、工资级别；pay(days) 为虚函数，按请假天数
// 计算实发基本工资，再由各派生类加上不同的业绩工资。
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Employee {
public:
    Employee(const string &n, int id, int g) : name(n), empNo(id), grade(g) {}
    virtual ~Employee() {}

    // 普通员工：基本工资 + 基本工资的一半作为业绩工资
    virtual double pay(int leaveDays) const { return baseSalary(leaveDays) * 1.5; }
    virtual string role() const { return "普通员工"; }

    string getName() const { return name; }
    int getEmpNo() const { return empNo; }
    int getGrade() const { return grade; }

protected:
    // 工资级别表，按 23 个工作日折算，请假按天扣减
    double baseSalary(int leaveDays) const {
        static const double table[8] = {500, 600, 750, 1000, 1400, 2000, 2800, 4000};
        const int g = (grade >= 0 && grade < 8) ? grade : 0;
        if (leaveDays < 0) leaveDays = 0;
        if (leaveDays > 23) leaveDays = 23;
        return table[g] * (23 - leaveDays) / 23.0;
    }

    string name;
    int empNo;
    int grade;
};

class Manager : virtual public Employee {
public:
    Manager(const string &n, int id, int g, double p, double f)
        : Employee(n, id, g), prize(p), factor(f) {}

    double pay(int leaveDays) const override {
        return baseSalary(leaveDays) + prize * factor;
    }
    string role() const override { return "经理"; }

protected:
    double prize;   // 固定奖金额
    double factor;  // 业绩系数
};

class Technician : virtual public Employee {
public:
    Technician(const string &n, int id, int g, double hb, double h, double pg)
        : Employee(n, id, g), hourlyBonus(hb), hours(h), progress(pg) {}

    double pay(int leaveDays) const override {
        return baseSalary(leaveDays) + hourlyBonus * hours * progress;
    }
    string role() const override { return "技术人员"; }

protected:
    double hourlyBonus;  // 每小时附加酬金
    double hours;        // 当月工作时数
    double progress;     // 研究完成进度系数
};

class Salesman : virtual public Employee {
public:
    Salesman(const string &n, int id, int g, double s, double pc)
        : Employee(n, id, g), sales(s), percent(pc) {}

    double pay(int leaveDays) const override {
        return baseSalary(leaveDays) + sales * percent;
    }
    string role() const override { return "销售员"; }

protected:
    double sales;    // 当月销售额
    double percent;  // 酬金提取百分比
};

// 开发部经理：既是经理也是技术人员，业绩工资取两者之和的一半
class DeveloperManager : public Manager, public Technician {
public:
    DeveloperManager(const string &n, int id, int g, double p, double f,
                     double hb, double h, double pg)
        : Employee(n, id, g),
          Manager(n, id, g, p, f),
          Technician(n, id, g, hb, h, pg) {}

    double pay(int leaveDays) const override {
        const double managerPart = Manager::prize * Manager::factor;
        const double techPart = Technician::hourlyBonus * Technician::hours * Technician::progress;
        return Employee::baseSalary(leaveDays) + (managerPart + techPart) / 2.0;
    }
    string role() const override { return "开发部经理"; }
};

// 销售部经理：经理固定奖金的一半 + 部门总销售额 × 提成比例
class SalesManager : public Manager, public Salesman {
public:
    SalesManager(const string &n, int id, int g, double p, double f,
                 double deptSales, double pc)
        : Employee(n, id, g),
          Manager(n, id, g, p, f),
          Salesman(n, id, g, deptSales, pc) {}

    double pay(int leaveDays) const override {
        return Employee::baseSalary(leaveDays) + Manager::prize / 2.0 +
               Salesman::sales * Salesman::percent;
    }
    string role() const override { return "销售部经理"; }
};

int main() {
    const int leaveDays = 2;

    vector<Employee *> staff;
    staff.push_back(new Employee("张三", 1001, 3));
    staff.push_back(new Manager("李四", 1002, 5, 2000.0, 1.2));
    staff.push_back(new Technician("王五", 1003, 4, 50.0, 120.0, 0.9));
    staff.push_back(new Salesman("赵六", 1004, 2, 80000.0, 0.03));
    staff.push_back(new DeveloperManager("孙七", 1005, 6, 1500.0, 1.1, 60.0, 100.0, 0.8));
    staff.push_back(new SalesManager("周八", 1006, 5, 3000.0, 1.0, 500000.0, 0.005));

    cout << fixed << setprecision(2);
    cout << "=== 运行时多态：统一按 Employee* 计算，请假 " << leaveDays << " 天 ===" << endl;
    double total = 0.0;
    for (size_t i = 0; i < staff.size(); ++i) {
        const double salary = staff[i]->pay(leaveDays);  // 动态绑定
        total += salary;
        cout << staff[i]->getEmpNo() << "  " << staff[i]->getName() << "  "
             << staff[i]->role() << "  工资 = " << salary << endl;
    }
    cout << "工资总额 = " << total << endl;

    cout << "\n=== 同名覆盖 vs 运行时多态 ===" << endl;
    Manager m("测试经理", 2001, 5, 2000.0, 1.2);
    cout << "直接对象调用 m.pay(2)      = " << m.pay(2) << "（编译期选中 Manager::pay）" << endl;
    Employee &e = m;
    cout << "基类引用调用 e.pay(2)      = " << e.pay(2) << "（运行期分派到 Manager::pay）" << endl;
    Employee ordinary("测试员工", 2002, 5);
    cout << "普通员工对象 pay(2)        = " << ordinary.pay(2) << "（Employee::pay）" << endl;

    for (size_t i = 0; i < staff.size(); ++i) {
        delete staff[i];  // Employee 的虚析构保证派生类析构被调用
    }
    staff.clear();

    return 0;
}
