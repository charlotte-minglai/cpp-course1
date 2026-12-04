#include "account.h"
#include "array.h"

#include <iomanip>
#include <iostream>
#include <string>

namespace {

int findById(const Array<Account*>& accounts, const std::string& id) {
    for (std::size_t i = 0; i < accounts.size(); ++i) {
        if (accounts[i]->id() == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void displayAll(const Array<Account*>& accounts) {
    std::cout << "--- 账户列表（共 " << accounts.size() << " 个）---\n";
    std::cout << std::left << std::setw(8) << "账号"
              << std::setw(10) << "户名"
              << std::right << std::setw(12) << "余额" << '\n';
    for (std::size_t i = 0; i < accounts.size(); ++i) {
        accounts[i]->display();
    }
}

} // namespace

int main() {
    Array<Account*> accounts;

    std::cout << "例 9-16：用 Array<Account*> 管理银行账户\n";
    std::cout << "命令：a 添加 / d 显示 / f 查找 / s 存款 / w 取款 / q 退出\n";
    std::cout << "----------------------------------------\n";

    std::string command;
    while (std::cin >> command) {
        if (command == "q") {
            break;
        }

        if (command == "a") {
            std::string id;
            std::string owner;
            double balance = 0.0;
            std::cin >> id >> owner >> balance;
            if (findById(accounts, id) != -1) {
                std::cout << "添加失败：" << id << " 已存在。\n";
                continue;
            }
            accounts.add(new Account(id, owner, balance));
            std::cout << "已添加账户 " << id << "（" << owner << "，余额 "
                      << std::fixed << std::setprecision(2) << balance << "）\n";
        } else if (command == "d") {
            displayAll(accounts);
        } else if (command == "f") {
            std::string id;
            std::cin >> id;
            int index = findById(accounts, id);
            if (index == -1) {
                std::cout << "未找到账户 " << id << "。\n";
            } else {
                std::cout << "找到账户：";
                accounts[static_cast<std::size_t>(index)]->display();
            }
        } else if (command == "s") {
            std::string id;
            double amount = 0.0;
            std::cin >> id >> amount;
            int index = findById(accounts, id);
            if (index == -1) {
                std::cout << "存款失败：未找到账户 " << id << "。\n";
            } else {
                accounts[static_cast<std::size_t>(index)]->deposit(amount);
                std::cout << "账户 " << id << " 存入 " << std::fixed << std::setprecision(2)
                          << amount << "，余额 "
                          << accounts[static_cast<std::size_t>(index)]->balance() << '\n';
            }
        } else if (command == "w") {
            std::string id;
            double amount = 0.0;
            std::cin >> id >> amount;
            int index = findById(accounts, id);
            if (index == -1) {
                std::cout << "取款失败：未找到账户 " << id << "。\n";
            } else if (!accounts[static_cast<std::size_t>(index)]->withdraw(amount)) {
                std::cout << "取款失败：" << id << " 余额不足。\n";
            } else {
                std::cout << "账户 " << id << " 取出 " << std::fixed << std::setprecision(2)
                          << amount << "，余额 "
                          << accounts[static_cast<std::size_t>(index)]->balance() << '\n';
            }
        } else {
            std::cout << "未知命令：" << command << '\n';
        }
    }

    // 容器只保存指针，不拥有对象；退出前必须自己 delete 每一个账户
    for (std::size_t i = 0; i < accounts.size(); ++i) {
        delete accounts[i];
    }
    std::cout << "程序结束，退出时仍存活的 Account 对象数：" << Account::liveCount() << '\n';
    return 0;
}
