# quicksort-performance

C++ benchmark that compares a recursive quicksort with `std::sort` on the same inputs.

The sorter uses median-of-three pivot selection and a three-way partition. Each dataset is timed over several trials, and the program prints the average milliseconds for quicksort and `std::sort`. Correctness is checked by asserting that both results match.

## What it measures

- Input size: 100,000 integers
- Trials: 7 runs per dataset; reported times are averages
- Datasets:
  - `random`: values drawn from `[0, n)` with a fixed seed
  - `sorted`: `0 .. n-1` in ascending order
  - `reverse`: the same range in descending order
  - `duplicates`: values drawn from `{0, ..., 9}`
- Timing covers only the sort itself, using `std::chrono::steady_clock`

Times depend on the machine, compiler, and optimization flags. Treat printed numbers as local measurements.

## Tech

- C++17
- Standard library only (`<algorithm>`, `<chrono>`, `<random>`, `<vector>`)

## Build and run

```sh
g++ -std=c++17 -Wall -Wextra -O2 main.cpp -o demo
./demo
```

Or:

```sh
make
./demo
```

A successful run prints a table of average times and exits with status 0. If the two sorts disagree, the program aborts on an assertion.

## Status

The benchmark described above is implemented and can be built with a C++17 compiler. Scope is a single-threaded integer sort with the pivot and partition described above.

## Provenance

The topic follows earlier notes on quicksort, complexity, and cache locality. Those notes did not include reproducible measured results, so this repository does not claim any historical timings.
