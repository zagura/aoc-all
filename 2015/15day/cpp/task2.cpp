/*
 * =====================================================================================
 *
 *       Filename:  task2.cpp
 *
 *    Description:  AoC 2015 - Day 15
 *                  --- Day 15: Science for Hungry People ---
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
#include <cinttypes>

using std::string;
using std::cin;
using std::cout;
using std::endl;
using std::vector;
using std::getline;
using std::stringstream;

std::string strip_one(std::string src) {
    return src.substr(0, src.size() - 1);
}

struct Ingredient {
    explicit Ingredient(const std::vector<std::string>& tokens) {
        capacity = stoi(strip_one(tokens[2]));
        durability = stoi(strip_one(tokens[4]));
        flavor = stoi(strip_one(tokens[6]));
        texture = stoi(strip_one(tokens[8]));
        calories = stoi(tokens[10]);
    }
    explicit Ingredient(): capacity(0), durability(0), flavor(0), texture(0), calories(0) {}
    int capacity;
    int durability;
    int flavor;
    int texture;
    int calories;
    void add(const Ingredient& in) {
        capacity += in.capacity;
        durability += in.durability;
        flavor += in.flavor;
        texture += in.texture;
        calories += in.calories;
    }
    uint64_t score() {
        if (calories != 500) {
            return 0;
        }
        uint64_t cap = capacity < 0 ? 0 : capacity;
        uint64_t dur = durability < 0 ? 0 : durability;
        uint64_t flav = flavor < 0 ? 0 : flavor;
        uint64_t text = texture < 0 ? 0 : texture;
        // uint64_t cal = calories < 0 ? 0 : calories;
        return cap * dur * flav * text;
    }
};

uint64_t max_score(std::vector<Ingredient>& ingredients, size_t current_ingredient, Ingredient total, int spoons_left) {
    if (spoons_left == 0) {
        uint64_t value = total.score();
        return value;
    } else if (current_ingredient == ingredients.size()) {
        return 0;
    }
    Ingredient total1 = total;
    total1.add(ingredients[current_ingredient]);
    uint64_t first = max_score(ingredients, current_ingredient, total1, spoons_left - 1);
    uint64_t second = 0;
    if (current_ingredient < ingredients.size() - 1) {
        Ingredient total2 = total;
        total2.add(ingredients[current_ingredient + 1]);
        second = max_score(ingredients, current_ingredient + 1, total2, spoons_left - 1);
    }
    if (first > second) {
        return first;
    }
    return second;
}

int main(int argc, char* argv[]) {
    std::ifstream input  { "input.in" };
    if (argc == 2) {
        input = std::ifstream { argv[1] };
    }


    std::vector<Ingredient> ingredients {};
    for (string line; getline(input, line);) {
        if (line.empty()) {
            continue;
        }
        stringstream ss { line };
        std::vector<string> tokens {};
        for (string token; getline(ss, token, ' ');) {
            tokens.push_back(token);
        }
        ingredients.emplace_back(tokens);
    }
    Ingredient total {};
    uint64_t result = max_score(ingredients, 0, total, 100);
    ::printf("Task 1 result: %" PRIu64 "\n", result);
    return 0;
}

