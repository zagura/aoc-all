/*
 * =====================================================================================
 *
 *       Filename:  task1.cpp
 *
 *    Description:  AoC 2026 - Day 4
 *                  --- Day 4: Perilous Pier ---
 *
 *        Version:  1.0
 *        Created:  04.12.2026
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

using std::string;
using std::cin;
using std::cout;
using std::endl;
using std::vector;
using std::getline;
using std::stringstream;

constexpr static const std::array<char, 6> alphabet {
    'r', 'o', 'y', 'g', 'b', 'v'
};

class Barcode {
public:
    std::string pattern;
    int last;
    explicit Barcode(const std::string& code) : pattern(code) {
        for (int i = code.size() - 1 ; i >= 0; --i) {
            if (code.at(i) != '?') {
                last = i;
                return;
            }
        }
        last = 0;
    }
    bool verify(const std::string& candidate) {
        if (candidate.empty()) {
            return false;
        }
        if (candidate.back() != pattern.at(candidate.size() - 1)
            and pattern.at(candidate.size() - 1) != '?') {
            return false;
        }
        size_t index = 0;
        for(auto c: pattern) {
            if (c != '?') {
                if (candidate.at(index % candidate.size()) != c) {
                    return false;
                }
            }
            index++;
        }
        return true;
    }
    int generator(std::string base, int& best) {
        if (static_cast<int>(base.size()) > best) {
            return base.size();
        }
        if (verify(base)) {
            printf("Matching pattern (%s): %s\n", base.c_str(),this->pattern.c_str());
            return base.size();
        }
        int min_len = pattern.size();
        for (auto& c: alphabet) {
            int res = generator(base + c, best);
            if (res < min_len) {
                min_len = res;
            }
            if (res < best) {
                best = res;
            }
        }
        return min_len;
    }
};

int main(int argc, char* argv[]) {
    std::ifstream input  { "input.in" };
    if (argc == 2) {
        input = std::ifstream { argv[1] };
    }
    std::vector<std::string> barcodes {};
    for (string line; getline(input, line);) {
        if (line.empty()) {
            continue;
        }
        barcodes.emplace_back(line);
    }
    int result = 0;
    for (const auto& bc: barcodes) {
        Barcode code(bc);
        int len = code.last + 1;
        int res = code.generator(std::string { "" }, len);
        printf("%s: %d\n", bc.c_str(), res);
        result += res;
    }
    ::printf("Task 1 result: %d\n", result);
    return 0;
}

