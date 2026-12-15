# Algorithms Assignment 1 - Course Scheduling

**Author:** Adib Abu Alazam

## Project Description

This project implements three course scheduling
problems using C++17.

## Algorithms

### Merge Sort
Sorts courses using the Divide and Conquer approach.

### COUNT - Greedy Algorithm
Selects the maximum number of non-overlapping
courses by choosing courses with the earliest
finish time.

### ROOMS - Greedy Algorithm
Allocates all courses to the minimum number
of classrooms.

### ENROLLMENTS - Dynamic Programming
Selects non-overlapping courses that maximize
the total number of enrollments.

## Project Structure

- Course.h - Course data structure.
- Algorithms.h - Function declarations.
- Algorithms.cpp - Algorithm implementations.
- main.cpp - Input and output handling.
- tests.cpp - Automated tests.
- doctest.h - Testing framework.
- testdata/ - Input and expected output files.

## Compilation

```bash
clang++ -std=c++17 -Wall -Wextra main.cpp Algorithms.cpp -o scheduler
```

## Running the Program

```bash
./scheduler < testdata/sample.in
```

## Running the Tests

```bash
clang++ -std=c++17 -Wall -Wextra tests.cpp Algorithms.cpp -o tests
./tests
```

## Comparing Expected Output

```bash
./scheduler < testdata/sample.in | diff -u testdata/sample.out -
```

## Test Results

- 14 test cases passed.
- 6820 assertions passed.
- 0 failures.

The tests include edge cases, tie-breaking,
random inputs and comparisons with exhaustive
search for small inputs.

## Development Environment

- Operating System: macOS (Apple Silicon ARM64)
- Compiler: Apple Clang 21.0.0
- C++ Standard: C++17
- Testing Framework: doctest 2.5.0
- IDE: Visual Studio Code