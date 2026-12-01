#!/usr/bin/env python3
# AoC 2026: Day X
import sys
import pathlib

def main():
    par = pathlib.Path().absolute().parent
    fname = par / "input.in"
    if len(sys.argv) > 1:
        fname = sys.argv[1]
    print(f"Input data filename: {fname.absolute()}")
    with open(fname, 'r', encoding="utf-8") as data:
        for line in data.readlines():
            pass



if __name__ == "__main__":
    main()
