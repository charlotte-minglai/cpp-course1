// 本文件故意展示两类非法的运算符重载：
// 1) 标准不允许重载的运算符：::  .  .*  ?:  sizeof
// 2) 只允许重载为非静态成员函数的运算符：=  []  ()  ->
// 该目录不参与正常编译，实际错误见同目录 说明.md。

struct X {
    int v;
};

// 1) 不能重载的运算符
int operator.(int) { return 0; }        // 成员访问 .
int operator::(int) { return 0; }       // 作用域解析 ::
int operator.*(int) { return 0; }       // 指向成员的指针 .*
int operator?(int) { return 0; }        // 三目运算符 ?:
int operator sizeof(int) { return 0; }  // sizeof

// 2) 只许非静态成员函数重载的运算符
X& operator=(X&, const X&);   // 赋值 =
int& operator[](X&, int);     // 下标 []
int operator()(X&, int);      // 函数调用 ()
int operator->(X&);           // 成员访问箭头 ->
