# Advent of Code 2026

My solutions for [Advent of Code 2026](https://adventofcode.com/2026).

Each `dayN/main.cpp` contains the solution for that day's challenge, and the
matching `dayN/input` file holds the puzzle input I received.

## Requirements

All solutions were compiled with **g++ 16.2.1 20260810**, but any C++ compiler
that supports **ISO C++20** should work fine.

## Compilation and execution

From the repository root:

```bash
cd day1
g++ main.cpp
./a.out < input
cd ..
```

Repeat for the day you want to run, replacing `day1` with `day2`, `day3`, etc.

You can also build with an explicit standard and output name:

```bash
g++ -std=c++20 -O2 main.cpp -o solution
./solution < input
```

## Updates

I plan to update this repo on every new Advent of Code 2026 challenge I'm able to solve.