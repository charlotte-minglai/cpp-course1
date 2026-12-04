// L3「AI 时代的 hello C++」——AI 风格版本
// 输入分子式，输出分子量；支持元素符号、数字下标和嵌套括号。
#include <cctype>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>

namespace {

const std::unordered_map<std::string, double>& atomic_weights() {
    static const std::unordered_map<std::string, double> table = {
        {"H", 1.008},   {"C", 12.011},  {"N", 14.007},  {"O", 15.999},
        {"Na", 22.990}, {"Mg", 24.305}, {"Al", 26.982}, {"Si", 28.085},
        {"P", 30.974},  {"S", 32.06},   {"Cl", 35.45},  {"K", 39.098},
        {"Ca", 40.078}, {"Fe", 55.845}, {"Cu", 63.546}, {"Zn", 65.38},
        {"Br", 79.904}, {"Ag", 107.868}, {"I", 126.904}, {"Ba", 137.327},
    };
    return table;
}

class FormulaParser {
public:
    explicit FormulaParser(std::string_view formula) : s_(formula), pos_(0) {}

    double parse() {
        if (s_.empty()) {
            throw std::runtime_error("empty formula");
        }
        const double mass = parse_group();
        if (pos_ != s_.size()) {
            throw std::runtime_error("unexpected '" + std::string(1, s_[pos_]) +
                                     "' at position " + std::to_string(pos_));
        }
        return mass;
    }

private:
    std::string_view s_;
    std::size_t pos_;

    double parse_group() {
        double sum = 0.0;
        while (pos_ < s_.size() && s_[pos_] != ')') {
            const char c = s_[pos_];
            if (c == '(') {
                ++pos_;
                const double inner = parse_group();
                if (pos_ >= s_.size() || s_[pos_] != ')') {
                    throw std::runtime_error("missing ')'");
                }
                ++pos_;
                sum += inner * parse_count();
            } else if (std::isupper(static_cast<unsigned char>(c))) {
                std::string symbol(1, c);
                ++pos_;
                if (pos_ < s_.size() &&
                    std::islower(static_cast<unsigned char>(s_[pos_]))) {
                    symbol += s_[pos_];
                    ++pos_;
                }
                const auto it = atomic_weights().find(symbol);
                if (it == atomic_weights().end()) {
                    throw std::runtime_error("unknown element: " + symbol);
                }
                sum += it->second * parse_count();
            } else {
                throw std::runtime_error("unexpected '" + std::string(1, c) +
                                         "' at position " + std::to_string(pos_));
            }
        }
        return sum;
    }

    int parse_count() {
        if (pos_ >= s_.size() ||
            !std::isdigit(static_cast<unsigned char>(s_[pos_]))) {
            return 1;
        }
        int count = 0;
        while (pos_ < s_.size() &&
               std::isdigit(static_cast<unsigned char>(s_[pos_]))) {
            count = count * 10 + (s_[pos_] - '0');
            ++pos_;
        }
        if (count == 0) {
            throw std::runtime_error("subscript must be positive");
        }
        return count;
    }
};

}  // namespace

int main() {
    const char* formulas[] = {"H2O",   "C9H8O4", "C6H12O6", "Ca(OH)2",
                              "NaCl",  "Xx2",    "C(OH"};

    std::cout << std::left << std::setw(14) << "formula" << std::right
              << std::setw(12) << "molar mass" << '\n';
    std::cout << std::string(28, '-') << '\n';

    for (const char* formula : formulas) {
        try {
            const double mass = FormulaParser(formula).parse();
            std::cout << std::left << std::setw(14) << formula << std::right
                      << std::fixed << std::setprecision(2) << std::setw(12)
                      << mass << '\n';
        } catch (const std::exception& e) {
            std::cout << std::left << std::setw(14) << formula << std::right
                      << std::setw(12) << "error"
                      << "  (" << e.what() << ")\n";
        }
    }
    return 0;
}
