/*
 * =====================================================================================
 *
 *       Filename:  task2.cpp
 *
 *    Description:  AoC 2015 - Day 16
 *                  --- Day 16: Aunt Sue ---
 *
 *        Version:  1.0
 *        Created:  03.11.2026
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

std::vector<std::string> split(std::string line, char sep = ' ') {
    stringstream ss { line };
    std::vector<string> tokens {};
    for (string token; getline(ss, token, sep);) {
        tokens.push_back(token);
    }
    return tokens;
}

std::string cut_one(const std::string& src) {
    return src.substr(0, src.size() - 1);
}

std::string cut_sep(const std::string& src, char sep) {
    if (src.back() == sep) {
        return cut_one(src);
    }
    return src;
}

struct Sue {
    Sue(std::string line) {
        auto tokens = split(line, ' ');
        number = std::stoi(cut_one(tokens[1]));
        for (size_t i = 2; i < tokens.size(); i += 2) {
            auto key = cut_one(tokens[i]);
            auto val = std::stoi(cut_sep(tokens[i + 1], ','));
            known[key] = val;
        }
    }
    int number;
    std::map<std::string, int> known;
};

std::map<std::string, int> machine_info() {
    std::ifstream out  { "out.in" };
    std::map<std::string, int> res {};
    for (string line; getline(out, line);) {
        if (line.empty()) {
            continue;
        }
        auto tokens = split(line, ' ');
        auto key = cut_one(tokens[0]);
        auto val = std::stoi(tokens[1]);
        res[key] = val;
    }
    return res;
}

bool compare(const std::map<string, int>& info, const Sue& sue) {
    int matched = 0;
    int unmatched = 0;
    for (const auto& [k, v]: info) {
        if (sue.known.contains(k)) {
            bool match = (v == sue.known.at(k));
            if (k == "cats" or k == "trees") {
                match = (v < sue.known.at(k));
            } else if (k == "pomeranians" or k == "goldfish") {
                match = (v > sue.known.at(k));
            }
            if (not match) {
                unmatched++;
                // return false;
            } else {
                matched++;
            }
        }
    }
    // ::printf("Sue %d: %d/%d -- %s\n", sue.number, matched, matched + unmatched, unmatched == 0 ? "OK" : "NOT OK");
    return (unmatched == 0);
}

int main(int argc, char* argv[]) {
    std::ifstream input  { "input.in" };
    if (argc == 2) {
        input = std::ifstream { argv[1] };
    }

    std::vector<Sue> aunts {};
    for (string line; getline(input, line);) {
        if (line.empty()) {
            continue;
        }
        aunts.emplace_back(line);
    }
    auto info = machine_info();
    int result = 0;
    for (const auto& sue: aunts) {
        if (compare(info, sue)) {
            result = sue.number;
        }

    }

    ::printf("Task 2 result: %d\n", result);
    return 0;
}

