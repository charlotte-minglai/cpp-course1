// 挑战题 8：信用卡账户 CreditAccount，支持透支，透支利率高于普通利率。
#ifndef CREDIT_ACCOUNT_H_
#define CREDIT_ACCOUNT_H_

class CreditAccount {
public:
    CreditAccount(int date, int id, double rate,
                  double creditLimit, double overdraftRate);

    void deposit(int date, double amount);
    void withdraw(int date, double amount);
    void settle(int date);
    void show() const;

    int getId() const { return id; }
    double getBalance() const { return balance; }
    double getCreditLimit() const { return creditLimit; }
    double getDebt() const;                  // 欠款额，余额为负时为正数
    double getOverdraftRate() const { return overdraftRate; }
    static double getTotal() { return total; }

private:
    void record(int date, double amount);
    double accumulate(int date) const;
    double applicableRate() const;           // 按余额正负选择普通/透支利率

    int id;
    double balance;                          // 可为负，表示欠款
    double rate;                             // 正常年利率
    double creditLimit;                      // 透支额度
    double overdraftRate;                    // 透支年利率（更高）
    int lastDate;
    double accumulation;
    static double total;
};

#endif // CREDIT_ACCOUNT_H_
