#pragma once
#include "ISortAlgorithm.h"

class BubbleSort : public ISortAlgorithm {
public:
    void sort(SortArray& arr, StepCallback onStep) override {
        const std::size_t n = arr.size();
        for (std::size_t i = 0; i < n - 1; ++i) {
            bool swapped = false;
            for (std::size_t j = 0; j < n - i - 1; ++j) {
                // Highlight the two elements being compared
                arr.highlight = {};
                arr.highlight.comparing1 = static_cast<int>(j);
                arr.highlight.comparing2 = static_cast<int>(j + 1);
                onStep(arr);

                if (arr.greater(j, j + 1)) {
                    arr.highlight.swapping1 = static_cast<int>(j);
                    arr.highlight.swapping2 = static_cast<int>(j + 1);
                    onStep(arr);

                    arr.swap(j, j + 1);
                    swapped = true;
                    onStep(arr);
                }
            }
            // Mark the last element of this pass as sorted
            arr.highlight = {};
            arr.highlight.sorted = static_cast<int>(n - i - 1);
            onStep(arr);

            if (!swapped) break; // already sorted — early exit
        }
        arr.highlight = {};
    }

    std::string name()       const override { return "Bubble Sort"; }
    std::string complexity() const override { return "O(n^2) avg/worst  |  O(n) best"; }
};