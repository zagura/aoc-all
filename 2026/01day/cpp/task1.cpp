/*
 * =====================================================================================
 *
 *       Filename:  task1.cpp
 *
 *    Description:  AoC 2026 - Day 1
 *                  --- Day 1: Dusty Shed ---
 *
 *        Version:  1.0
 *        Created:  01.12.2026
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
#include <list>
#include <map>
#include <set>
#include <climits>
#include <cinttypes>

using std::string;
using std::cin;
using std::cout;
using std::endl;
using std::vector;
using std::getline;
using std::stringstream;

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
        int num = std::stoi(line);
        containers.push_back(num);
    }
    std::map<int, int> counts {};
    for (auto n: containers) {
        counts[n]++;
    }
    std::vector<std::pair<int, int>> count_list {};
    for (auto [k, v]: counts) {
        count_list.emplace_back(k, v);
    }
    // reverse sort
    std::sort(count_list.begin(), count_list.end(), [](auto p1, auto p2) { return p2.second < p1.second; });
    uint64_t result = 1;
    for (size_t i = 0; i < 3; i++) {
        result *= count_list[i].first;
    }
    ::printf("Task 1 result: %" PRIu64 "\n", result);
    return 0;
}

