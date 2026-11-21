// 编程练习 6-21：统计一条英文句子中字母的个数
#include <cctype>
#include <iostream>
#include <string>
using namespace std;

int countLetters(const string &s)
{
    int count = 0;
    for (char ch : s)
    {
        // 先转换为 unsigned char，避免负值传给 isalpha 产生未定义行为
        if (isalpha(static_cast<unsigned char>(ch)))
            ++count;
    }
    return count;
}

int main()
{
    cout << "Enter an English sentence: ";
    string sentence;
    getline(cin, sentence);

    cout << "The sentence contains " << countLetters(sentence)
         << " letter(s)." << endl;
    return 0;
}
