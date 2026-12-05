/*
 * =====================================================================================
 *
 *       Filename:  task2.cpp
 *
 *    Description:  AoC 2026 - Day 5
 *                  --- Day 5: Rhythmic Factory ---
 *
 *        Version:  1.0
 *        Created:  05.12.2026
 *
 *         Author:  Michał Zagórski (zagura), <zagura6@gmail.com>
 *
 * =====================================================================================
 */
#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <string>
#include <fstream>
#include <array>
#include <map>
#include <set>
#include <climits>
#include <memory>
#include <cinttypes>

using std::string;
using std::cin;
using std::cout;
using std::endl;
using std::vector;
using std::getline;
using std::stringstream;
class Operation {
public:
    Operation() = default;
    virtual int64_t apply(int64_t input) const = 0;
    virtual std::string name() const = 0;
};

class Add: public Operation {
public:
    explicit Add(int64_t val) noexcept : n(val) {};
    int64_t apply(int64_t input) const override {
        return input * 10 + n;
    }
    std::string name() const override {
        return std::string("add") + std::to_string(n);
    }
    int64_t n;
};

class Mul: public Operation {
public:
    explicit Mul(int64_t val) noexcept : n(val) {};
    int64_t apply(int64_t input) const override {
        return input * n;
    }
    std::string name() const override {
        return std::string("mul") + std::to_string(n);
    }
    int64_t n;
};

class Div: public Operation {
public:
    explicit Div(int64_t val) noexcept : n(val) {};
    int64_t apply(int64_t input) const override {
        return input / n;
    }
    std::string name() const override {
        return std::string("div") + std::to_string(n);
    }
    int64_t n;
};

class Oct: public Operation {
public:
    explicit Oct(void) = default;
    int64_t apply(int64_t input) const override {
        int64_t output = 0;
        int64_t mul = 1;
        while (input > 0) {
            int64_t digit = input % 8;
            output += (mul * digit);
            mul *= 10;
            input /= 8;
        }
        return output;
    }
    std::string name() const override {
        return std::string("oct");
    }
};


class Replace: public Operation {
public:
    explicit Replace(int s, int d) noexcept : src(s), dst(d) {};
    std::string name() const override {
        return std::string("replace") + std::to_string(src) + "-> " + std::to_string(dst);
    }
    int64_t apply(int64_t input) const override {
        int64_t output = 0;
        int64_t mul = 1;
        if (input == 0 and src == 0) {
            output = dst;
        }
        while (input > 0) {
            int64_t digit = input % 10;
            if (digit == src) {
                digit = dst;
            }
            output += (mul * digit);
            mul *= 10;
            input /= 10;
        }
        return output;
    }
    int src;
    int dst;
};

class Bksp: public Operation {
public:
    explicit Bksp(void) = default;
    std::string name() const override {
        return std::string("bksp");
    }
    int64_t apply(int64_t input) const override {
        return input / 10;
    }
};
using Buttons = std::vector<std::shared_ptr<Operation>>;
void get_values(const Buttons& buttons, int left, int last_value, std::vector<int64_t>& values, const Buttons& bts) {
    if (left == 0) {
        values.push_back(last_value);
        std::string ops = "[";
        for (const auto& op: bts) {
            ops += op->name() + ',' + ' ';
        }
        ops += ']';
        printf("Value: %d, %s\n", last_value, ops.c_str());
        return;
    }
    for (const auto& b: buttons) {
        Buttons b2 = bts;
        b2.emplace_back(b);
        get_values(buttons, left - 1, b->apply(last_value), values, b2);
    }
    return;
}

void get_values2(const Buttons& buttons, int last_value, std::set<int64_t>& values) {
    if (values.contains(last_value) or last_value >= 10000) {
        return;
    }
    values.insert(last_value);
    for (const auto& b: buttons) {
        get_values2(buttons, b->apply(last_value), values);
    }
    return;
}

Buttons get_buttons(const std::vector<std::string>& tokens) {
    Buttons buttons {};
    for (const auto& token: tokens) {
        switch(token[1]) {
        case 'o':
            buttons.push_back(std::make_shared<Oct>());
            break;
        case 'b':
            buttons.push_back(std::make_shared<Bksp>());
            break;
        case '*':
            buttons.push_back(std::make_shared<Mul>(std::stoi(token.substr(2, token.size() - 3))));
            break;
        case '/':
            buttons.push_back(std::make_shared<Div>(std::stoi(token.substr(2, token.size() - 3))));
            break;
        default:
            if (token[2] == '-') {
                buttons.push_back(std::make_shared<Replace>(token[1] - '0', token[4] - '0'));
            } else {
                buttons.push_back(std::make_shared<Add>(std::stoi(token.substr(1, token.size() - 2))));
            }
        }
    }
    return buttons;
}

int main(int argc, char* argv[]) {
    std::ifstream input  { "input.in" };
    if (argc == 2) {
        input = std::ifstream { argv[1] };
    }

    string line;
    getline(input, line);
    stringstream ss { line };
    std::vector<string> tokens {};
    for (string token; getline(ss, token, ' ');) {
        tokens.push_back(token);
    }
    Buttons bts = get_buttons(tokens);
    for (const auto& b: bts) {
        printf("Button: %s\n", b->name().c_str());
    }
    std::set<int64_t> vals {};
    get_values2(bts, 0, vals);
    int64_t result = 0;
    for (const auto& v: vals) {
        // printf("Val: %" PRId64 "\n", v);
        result += v;
    }
    ::printf("Task 1 result: %" PRId64 "\n", result);
    return 0;
}

