// 用 stringstream 切分 CSV，计算每个学生的平均分；空字段按“缺失”处理。
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> split_csv(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;
    while (std::getline(ss, field, ',')) {
        fields.push_back(field);
    }
    // getline 遇到行尾的逗号时不会再产生一个空字段，这里补上
    if (!line.empty() && line.back() == ',') {
        fields.push_back("");
    }
    return fields;
}

int main() {
    const std::string csv =
        "name,chinese,math,english\n"
        "Alice,90,85,92\n"
        "Bob,78,88,80\n"
        "Carol,100,95,98\n"
        "Dave,70,,75\n";

    std::istringstream in(csv);
    std::string line;
    std::getline(in, line);  // 跳过表头

    std::cout << std::left << std::setw(8) << "name" << std::right
              << std::setw(10) << "chinese" << std::setw(10) << "math"
              << std::setw(10) << "english" << std::setw(10) << "average"
              << '\n';
    std::cout << std::string(48, '-') << '\n';

    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        const std::vector<std::string> fields = split_csv(line);
        if (fields.size() < 4) {
            std::cout << "bad row: " << line << '\n';
            continue;
        }

        double sum = 0.0;
        int count = 0;
        std::cout << std::left << std::setw(8) << fields[0] << std::right;
        for (std::size_t i = 1; i <= 3; ++i) {
            if (fields[i].empty()) {
                std::cout << std::setw(10) << "missing";
                continue;
            }
            const double value = std::stod(fields[i]);
            sum += value;
            ++count;
            std::cout << std::fixed << std::setprecision(1) << std::setw(10)
                      << value;
        }
        const double average = (count == 0) ? 0.0 : sum / count;
        std::cout << std::fixed << std::setprecision(2) << std::setw(10)
                  << average << '\n';
    }
    return 0;
}
