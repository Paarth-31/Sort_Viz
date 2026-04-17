#pragma once
#include "ISortAlgorithm.h"

class SelectionSort : public ISortAlgorithm {
public:
    void sort(SortArray& arr, StepCallback onStep) override {
        const std::size_t n = arr.size();
        for (std::size_t i = 0; i < n - 1; ++i) {
            std::size_t minIdx = i;

            for (std::size_t j = i + 1; j < n; ++j) {
                arr.highlight = {};
                arr.highlight.comparing1 = static_cast<int>(minIdx);
                arr.highlight.comparing2 = static_cast<int>(j);
                arr.highlight.pivot      = static_cast<int>(i); // current position
                onStep(arr);

                if (arr.less(j, minIdx)) {
                    minIdx = j;
                }
            }

            if (minIdx != i) {
                arr.highlight = {};
                arr.highlight.swapping1 = static_cast<int>(i);
                arr.highlight.swapping2 = static_cast<int>(minIdx);
                onStep(arr);

                arr.swap(i, minIdx);
                onStep(arr);
            }

            arr.highlight = {};
            arr.highlight.sorted = static_cast<int>(i);
            onStep(arr);
        }
        arr.highlight = {};
    }

    std::string name()       const override { return "Selection Sort"; }
    std::string complexity() const override { return "O(n^2) always  |  O(n) swaps"; }
};