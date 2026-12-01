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
#include <string>

using std::string;
using std::cin;
using std::cout;
using std::endl;
using std::vector;
using std::getline;
using std::stringstream;

int main() {
    string floors;
    getline(std::cin, floors);
    int floor = 0;
    for (char c: floors) {
        switch (c) {
            case '(':
                floor++;
                break;
            case ')':
                floor--;
                break;
        }
    }
    cout << "Task 1 answer: " << floor << endl;
    return 0;
}

