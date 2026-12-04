// L3「AI 时代的 hello C++」——手写版本
// 输入分子式，输出分子量。支持元素符号、数字下标和一层层括号。
// 写法刻意保持朴素：用数组查表、用下标引用递归、用全局标志报错。
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

struct Element {
    const char* symbol;
    double weight;
};

const Element ELEMENTS[] = {
    {"H", 1.008},   {"C", 12.011},  {"N", 14.007},  {"O", 15.999},
    {"Na", 22.990}, {"Mg", 24.305}, {"Al", 26.982}, {"Si", 28.085},
    {"P", 30.974},  {"S", 32.06},   {"Cl", 35.45},  {"K", 39.098},
    {"Ca", 40.078}, {"Fe", 55.845}, {"Cu", 63.546}, {"Zn", 65.38},
};
const int ELEMENT_COUNT = sizeof(ELEMENTS) / sizeof(ELEMENTS[0]);

bool g_ok = true;
std::string g_error;

double element_weight(const std::string& symbol) {
    for (int i = 0; i < ELEMENT_COUNT; ++i) {
        if (symbol == ELEMENTS[i].symbol) {
            return ELEMENTS[i].weight;
        }
    }
    return -1.0;
}

int read_count(const std::string& s, std::size_t& i) {
    if (i >= s.size() || !std::isdigit(static_cast<unsigned char>(s[i]))) {
        return 1;
    }
    int n = 0;
    while (i < s.size() && std::isdigit(static_cast<unsigned char>(s[i]))) {
        n = n * 10 + (s[i] - '0');
        ++i;
    }
    return n;
}

double parse_group(const std::string& s, std::size_t& i) {
    double sum = 0.0;
    while (i < s.size() && s[i] != ')') {
        if (s[i] == '(') {
            ++i;
            const double inner = parse_group(s, i);
            if (i >= s.size() || s[i] != ')') {
                g_error = "missing ')'";
                g_ok = false;
                return 0.0;
            }
            ++i;
            sum += inner * read_count(s, i);
        } else if (std::isupper(static_cast<unsigned char>(s[i]))) {
            std::string symbol(1, s[i]);
            ++i;
            if (i < s.size() &&
                std::islower(static_cast<unsigned char>(s[i]))) {
                symbol += s[i];
                ++i;
            }
            const double w = element_weight(symbol);
            if (w < 0.0) {
                g_error = "unknown element: " + symbol;
                g_ok = false;
                return 0.0;
            }
            sum += w * read_count(s, i);
        } else {
            g_error = "bad character: ";
            g_error += s[i];
            g_ok = false;
            return 0.0;
        }
    }
    return sum;
}

double formula_weight(const std::string& formula, bool& ok) {
    g_ok = true;
    g_error.clear();
    std::size_t i = 0;
    const double mass = parse_group(formula, i);
    if (i != formula.size() && g_ok) {
        g_error = "extra characters at position " + std::to_string(i);
        g_ok = false;
    }
    ok = g_ok;
    return mass;
}

int main() {
    const char* formulas[] = {"H2O",  "C9H8O4", "C6H12O6", "Ca(OH)2",
                              "NaCl", "Xx2",    "C(OH"};

    std::cout << std::left << std::setw(14) << "formula" << std::right
              << std::setw(12) << "molar mass" << '\n';
    std::cout << std::string(28, '-') << '\n';

    for (const char* f : formulas) {
        bool ok = false;
        const double mass = formula_weight(f, ok);
        std::cout << std::left << std::setw(14) << f << std::right
                  << std::fixed << std::setprecision(2);
        if (ok) {
            std::cout << std::setw(12) << mass << '\n';
        } else {
            std::cout << std::setw(12) << "error";
            if (!g_error.empty()) {
                std::cout << "  (" << g_error << ")";
            }
            std::cout << '\n';
        }
    }
    return 0;
}
