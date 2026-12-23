Local build and run on this machine (g++ 13.3.0, `-std=c++17 -O2`):

```text
n=100000, trials=7, times are averages in milliseconds
dataset              quicksort     std::sort
random                   8.709         6.111
sorted                   6.781         0.813
reverse                  5.220         0.578
duplicates               1.566         2.049
```

Exit code 0. Times vary by machine, compiler, and load; treat them as one local sample.
