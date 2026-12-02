/*
 * =====================================================================================
 *
 *       Filename:  task1.cpp
 *
 *    Description:  AoC 2026 - Day 2
 *
 *        Version:  1.0
 *        Created:  02.12.2026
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
#include <cinttypes>

using std::string;
using std::cin;
using std::cout;
using std::endl;
using std::vector;
using std::getline;
using std::stringstream;

std::string rearrange(std::string program) {
    std::array<char, 6> order = {'r', 'v', 'b', 'g', 'y', 'o'};
    std::string new_program = "";
    for (auto l: order) {
        for (auto c: program) {
            if (c == l) {
                new_program += c;
            }
        }
    }
    return new_program;
}

int main(int argc, char* argv[]) {
    std::ifstream input  { "input.in" };
    if (argc == 2) {
        input = std::ifstream { argv[1] };
    }
    static std::map<char, int> waypoints = {};
    waypoints['r'] =  0;
    waypoints['o'] =  1;
    waypoints['y'] =  2;
    waypoints['g'] =  3;
    waypoints['b'] =  4;
    waypoints['v'] =  5;
    constexpr int waypoint_count = 6;
    string line;
    getline(input, line);


    uint64_t result = 0;
    int last = 0;
    // int last = result;
    line = rearrange(line);
    for (size_t i = 0; i < line.size(); i++) {
        int w = waypoints.at(line[i]);
        if (w <= last) {
            int diff = last - w;
            result += (waypoint_count - diff);
        } else {
            result += (w - last);
        }
        last = w;
    }
    ::printf("Task 1 result: %" PRIu64 "\n", result);
    return 0;
}

