#!/usr/bin/env python3
# AoC 2026: Day 1
import sys
import pathlib

def main():
    par = pathlib.Path().absolute().parent
    fname = par / "input.in"
    if len(sys.argv) > 1:
        fname = sys.argv[1]
    print(f"Input data filename: {fname.absolute()}")
    numbers = []
    with open(fname, 'r', encoding="utf-8") as data:
        for line in data.readlines():
            if line.strip():
                numbers.append(int(line.strip()))
    count_map = {}
    for n in numbers:
        count_map[n] = count_map.get(n, 0) + 1
    # Reverse map
    # rev_map = { v: k for k, v in count_map.items() }
    sorted_map = sorted([ (k, v) for k, v in count_map.items() ], key=lambda x: x[1])
    t1 = sorted_map[-3][0] * sorted_map[-2][0] * sorted_map[-1][0]
    t2 = sorted_map[0][0] * sorted_map[1][0] * sorted_map[2][0]
    print(f"Task 1: {t1}")
    print(f"Task 2: {t2}")


if __name__ == "__main__":
    main()
