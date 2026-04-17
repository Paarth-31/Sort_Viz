#pragma once
#include <algorithm>
#include <numeric>
#include <random>
#include <vector>

// Generates different starting array configurations.
// Each returns a vector of n integers in a specific arrangement.
namespace ArrayFactory {

    // Fully shuffled random permutation of 1..n
    inline std::vector<int> random(int n) {
        std::vector<int> v(static_cast<std::size_t>(n));
        std::iota(v.begin(), v.end(), 1);
        std::mt19937 rng(std::random_device{}());
        std::shuffle(v.begin(), v.end(), rng);
        return v;
    }

    // Already sorted — best case for bubble/insertion
    inline std::vector<int> sorted(int n) {
        std::vector<int> v(static_cast<std::size_t>(n));
        std::iota(v.begin(), v.end(), 1);
        return v;
    }

    // Reverse sorted — worst case for bubble/insertion/selection
    inline std::vector<int> reverseSorted(int n) {
        std::vector<int> v(static_cast<std::size_t>(n));
        std::iota(v.rbegin(), v.rend(), 1);
        return v;
    }

    // Nearly sorted — only a few elements out of place
    inline std::vector<int> nearlySorted(int n) {
        std::vector<int> v(static_cast<std::size_t>(n));
        std::iota(v.begin(), v.end(), 1);
        std::mt19937 rng(42);
        // Swap ~5% of elements randomly
        int swaps = std::max(1, n / 20);
        std::uniform_int_distribution<int> dist(0, n - 1);
        for (int i = 0; i < swaps; ++i) {
            std::swap(v[static_cast<std::size_t>(dist(rng))],
                      v[static_cast<std::size_t>(dist(rng))]);
        }
        return v;
    }

    // All elements the same — pathological case
    inline std::vector<int> allSame(int n) {
        return std::vector<int>(static_cast<std::size_t>(n), 42);
    }

} // namespace ArrayFactory