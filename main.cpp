#include <algorithm>
#include <cassert>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr int kSize = 100000;
constexpr int kTrials = 7;
constexpr unsigned kSeed = 42;

void median_of_three(std::vector<int>& a, int left, int right) {
    const int mid = left + (right - left) / 2;
    if (a[mid] < a[left]) {
        std::swap(a[mid], a[left]);
    }
    if (a[right] < a[left]) {
        std::swap(a[right], a[left]);
    }
    if (a[right] < a[mid]) {
        std::swap(a[right], a[mid]);
    }
    std::swap(a[mid], a[right]);
}

// Recursive quicksort with median-of-three pivot selection and a
// three-way partition so equal keys do not unbalance the recursion.
void quicksort(std::vector<int>& a, int left, int right) {
    while (left < right) {
        median_of_three(a, left, right);
        const int pivot = a[right];
        int lt = left;
        int i = left;
        int gt = right;
        while (i <= gt) {
            if (a[i] < pivot) {
                std::swap(a[lt++], a[i++]);
            } else if (a[i] > pivot) {
                std::swap(a[i], a[gt--]);
            } else {
                ++i;
            }
        }
        if (lt - left < right - gt) {
            quicksort(a, left, lt - 1);
            left = gt + 1;
        } else {
            quicksort(a, gt + 1, right);
            right = lt - 1;
        }
    }
}

std::vector<int> make_random(int n, unsigned seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, n - 1);
    std::vector<int> values(n);
    for (int& value : values) {
        value = dist(rng);
    }
    return values;
}

std::vector<int> make_sorted(int n) {
    std::vector<int> values(n);
    for (int i = 0; i < n; ++i) {
        values[i] = i;
    }
    return values;
}

std::vector<int> make_reverse(int n) {
    std::vector<int> values = make_sorted(n);
    std::reverse(values.begin(), values.end());
    return values;
}

std::vector<int> make_duplicates(int n, unsigned seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, 9);
    std::vector<int> values(n);
    for (int& value : values) {
        value = dist(rng);
    }
    return values;
}

double milliseconds_since(std::chrono::steady_clock::time_point start) {
    const auto end = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

struct Timing {
    double quicksort_ms = 0.0;
    double std_sort_ms = 0.0;
};

Timing time_once(const std::vector<int>& input) {
    std::vector<int> quick_data = input;
    std::vector<int> std_data = input;

    const auto quick_start = std::chrono::steady_clock::now();
    if (!quick_data.empty()) {
        quicksort(quick_data, 0, static_cast<int>(quick_data.size()) - 1);
    }
    const double quick_ms = milliseconds_since(quick_start);

    const auto std_start = std::chrono::steady_clock::now();
    std::sort(std_data.begin(), std_data.end());
    const double std_ms = milliseconds_since(std_start);

    assert(quick_data == std_data);
    return {quick_ms, std_ms};
}

Timing average_timing(const std::vector<int>& input, int trials) {
    Timing total;
    for (int trial = 0; trial < trials; ++trial) {
        const Timing sample = time_once(input);
        total.quicksort_ms += sample.quicksort_ms;
        total.std_sort_ms += sample.std_sort_ms;
    }
    total.quicksort_ms /= trials;
    total.std_sort_ms /= trials;
    return total;
}

void print_row(const std::string& name, const Timing& timing) {
    std::cout << std::left << std::setw(16) << name
              << std::right << std::setw(14) << std::fixed << std::setprecision(3)
              << timing.quicksort_ms
              << std::setw(14) << timing.std_sort_ms << '\n';
}

}  // namespace

int main() {
    const std::vector<std::pair<std::string, std::vector<int>>> datasets = {
        {"random", make_random(kSize, kSeed)},
        {"sorted", make_sorted(kSize)},
        {"reverse", make_reverse(kSize)},
        {"duplicates", make_duplicates(kSize, kSeed)},
    };

    std::cout << "n=" << kSize << ", trials=" << kTrials
              << ", times are averages in milliseconds\n";
    std::cout << std::left << std::setw(16) << "dataset"
              << std::right << std::setw(14) << "quicksort"
              << std::setw(14) << "std::sort" << '\n';

    for (const auto& dataset : datasets) {
        print_row(dataset.first, average_timing(dataset.second, kTrials));
    }
    return 0;
}
