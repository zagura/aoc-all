/*
 * =====================================================================================
 *
 *       Filename:  task2.cpp
 *
 *    Description:  AoC 2015 - Day 17
 *                  --- Day 17: No Such Thing as Too Much ---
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

constexpr int total_capacity = 150;

int count_possible(const vector<int>& containers, int left, int current, int count, std::map<int, int>& res) {
    if (left == 0) {
        res[count] += 1;
        return 1;
    } else if (current == containers.size() or left < 0) {
        return 0;
    }
    return count_possible(containers, left - containers[current], current + 1, count + 1, res)
           + count_possible(containers, left, current + 1, count, res);
}

int main(int argc, char* argv[]) {
    std::ifstream input  { "input.in" };
    if (argc == 2) {
        input = std::ifstream { argv[1] };
    }

    std::vector<int> containers {};
    for (string line; getline(input, line);) {
        if (line.empty()) {
            continue;
        }
        containers.push_back(std::stoi(line));
    }
    std::map<int, int> res {};
    int result = count_possible(containers, total_capacity, 0, 0, res);
    int min_val = containers.size();
    int res2 = 0;
    for (const auto& [k, v]: res) {
        if (k < min_val) {
            min_val = k;
            res2 = v;
        }
    }
    ::printf("Task 1 result: %d\n", result);
    ::printf("Task 2 result: %d\n", res2);
    return 0;
}

