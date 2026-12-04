// 教材 SavingsAccount 的头文件：类声明 + 头文件卫士。
#ifndef __ACCOUNT_H__
#define __ACCOUNT_H__

class SavingsAccount {
public:
    SavingsAccount(int date, int id, double rate);

    void deposit(int date, double amount);
    void withdraw(int date, double amount);
    void settle(int date);
    void show() const;

    int getId() const { return id; }
    double getBalance() const { return balance; }
    double getRate() const { return rate; }

    // 静态成员函数：不依赖具体对象，可直接 SavingsAccount::getTotal()
    static double getTotal() { return total; }

private:
    void record(int date, double amount);
    double accumulate(int date) const;

    int id;                    // 账号
    double balance;            // 余额
    double rate;               // 年利率
    int lastDate;              // 上次计息/交易的日期
    double accumulation;       // 按日累计的余额（元·日）
    static double total;       // 所有账户的总金额，全类共享
};

#endif // __ACCOUNT_H__
