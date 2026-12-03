/*
 * =====================================================================================
 *
 *       Filename:  task1.cpp
 *
 *    Description:  AoC 2026 - Day 3
 *
 *        Version:  1.0
 *        Created:  03.12.2026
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
#include <print>

using std::string;
using std::cin;
using std::cout;
using std::endl;
using std::vector;
using std::getline;
using std::stringstream;

bool is_square(char tl, char tr, char bl, char br) {
    return (tl == '#') and (tr == '#') and (bl == '#') and (br == '#');
}

uint64_t count_squares(std::vector<std::string>& forest) {
    uint64_t res = 0;
    int height = forest.size();
    int width = forest.front().size();
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            // Top left corner of squares
            if (forest[i][j] == '#') {
                for (int diff = 1; diff < (height - i)  && diff < (width - j); diff++) {
                    if (is_square(forest[i][j], forest[i][j+diff], forest[i + diff][j], forest[i+diff][j+diff])) {
                        res++;
                    }
                }
            }
        }
    }
    return res;
}

int main(int argc, char* argv[]) {
    std::ifstream input  { "input.in" };
    if (argc == 2) {
        input = std::ifstream { argv[1] };
    }
    std::vector<std::string> forest {};
    for (string line; getline(input, line);) {
        if (line.empty()) {
            continue;
        }
        forest.push_back(line);
    }
    uint64_t result = count_squares(forest);
    std::println("Task 1 result {}", result);
    return 0;
}

