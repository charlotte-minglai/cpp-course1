// 文件 I/O：用 ofstream 写日志，再用 ifstream 读回来验证。
#include <cstdio>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>

std::string timestamp() {
    const std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);
    char buffer[32] = {0};
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local);
    return std::string(buffer);
}

int main() {
    const char* path = "app.log";

    // 清掉上次运行留下的文件，保证每次输出都是 4 行
    std::remove(path);

    {
        std::ofstream fout(path, std::ios::app);
        if (!fout) {
            std::cerr << "cannot open " << path << " for writing\n";
            return 1;
        }
        fout << timestamp() << " [INFO] program started\n";
        fout << timestamp() << " [INFO] user=Alice action=login\n";
        fout << timestamp() << " [WARN] disk usage 85%\n";
        fout << timestamp() << " [INFO] program finished\n";
    }

    std::ifstream fin(path);
    if (!fin) {
        std::cerr << "cannot open " << path << " for reading\n";
        return 1;
    }

    std::cout << "--- log content ---\n";
    std::string line;
    int lines = 0;
    while (std::getline(fin, line)) {
        ++lines;
        std::cout << line << '\n';
    }
    fin.close();

    std::cout << "lines = " << lines << '\n';
    const int removed = std::remove(path);
    std::cout << "remove " << path << ": "
              << (removed == 0 ? "ok" : "failed") << '\n';
    return 0;
}
