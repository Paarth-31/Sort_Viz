#pragma once
#include <vector>
#include <cstddef>

// Tracks which indices are "active" (being compared or swapped)
// so the renderer can highlight them in a different color.
struct HighlightState {
    int comparing1 = -1;  // index being compared (left)
    int comparing2 = -1;  // index being compared (right)
    int swapping1  = -1;  // index being swapped
    int swapping2  = -1;  // index being swapped
    int pivot      = -1;  // pivot element (quicksort)
    int sorted     = -1;  // newly placed in final position
};

// SortArray wraps the integer array and exposes every primitive operation (compare, swap, set) as instrumented calls that record statistics.
// Algorithms never touch the raw vector directly — they go through this class, which keeps the comparison and swap counts accurate.
class SortArray {
public:
    explicit SortArray(std::vector<int> data)
        : m_data(std::move(data))
        , m_comparisons(0)
        , m_swaps(0)
    {}

    // --- Element access ---
    int  get(std::size_t i) const { return m_data[i]; }
    void set(std::size_t i, int v) { m_data[i] = v; }
    std::size_t size() const { return m_data.size(); }
    const std::vector<int>& data() const { return m_data; }

    // --- Instrumented operations ---
    // Returns true if data[i] < data[j], increments comparison counter
    bool less(std::size_t i, std::size_t j) {
        ++m_comparisons;
        return m_data[i] < m_data[j];
    }

    // Returns true if data[i] > data[j], increments comparison counter
    bool greater(std::size_t i, std::size_t j) {
        ++m_comparisons;
        return m_data[i] > m_data[j];
    }

    // Returns true if val < data[j], increments comparison counter
    bool lessVal(int val, std::size_t j) {
        ++m_comparisons;
        return val < m_data[j];
    }

    // Swaps data[i] and data[j], increments swap counter
    void swap(std::size_t i, std::size_t j) {
        ++m_swaps;
        std::swap(m_data[i], m_data[j]);
    }

    // --- Statistics ---
    long long comparisons() const { return m_comparisons; }
    long long swaps()       const { return m_swaps; }

    void resetStats() {
        m_comparisons = 0;
        m_swaps       = 0;
    }

    // --- Highlight state (set by algorithms for the renderer) ---
    HighlightState highlight;

private:
    std::vector<int> m_data;
    long long        m_comparisons;
    long long        m_swaps;
};