// 编程练习 6-22：用递归函数使字符串 s 倒序
#include <iostream>
#include <string>
#include <utility>
using namespace std;

// 递归辅助函数：把 s[left..right] 就地倒序
void reverse(string &s, int left, int right)
{
    if (left >= right) // 只剩一个字符或已经没有字符
        return;
    swap(s[left], s[right]);
    reverse(s, left + 1, right - 1); // 规模缩小，继续处理内部
}

// 对外接口
void reverse(string &s)
{
    if (!s.empty())
        reverse(s, 0, static_cast<int>(s.size()) - 1);
}

int main()
{
    string tests[] = {"abcdef", "hello world", "C++", "a", ""};

    for (string s : tests)
    {
        string original = s;
        reverse(s);
        cout << "\"" << original << "\" -> \"" << s << "\"" << endl;
    }
    return 0;
}
