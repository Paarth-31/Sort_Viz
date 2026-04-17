#pragma once
#include "ISortAlgorithm.h"

class InsertionSort : public ISortAlgorithm {
public:
    void sort(SortArray& arr, StepCallback onStep) override {
        const std::size_t n = arr.size();
        for (std::size_t i = 1; i < n; ++i) {
            int key = arr.get(i);
            int j   = static_cast<int>(i) - 1;

            arr.highlight = {};
            arr.highlight.pivot = static_cast<int>(i); // element being inserted
            onStep(arr);

            while (j >= 0 && arr.lessVal(key, static_cast<std::size_t>(j))) {
                arr.highlight = {};
                arr.highlight.comparing1 = j;
                arr.highlight.comparing2 = j + 1;
                arr.highlight.pivot      = static_cast<int>(i);
                onStep(arr);

                arr.set(static_cast<std::size_t>(j + 1), arr.get(static_cast<std::size_t>(j)));
                arr.highlight.swapping1 = j;
                arr.highlight.swapping2 = j + 1;
                onStep(arr);

                --j;
            }
            arr.set(static_cast<std::size_t>(j + 1), key);

            arr.highlight = {};
            arr.highlight.sorted = j + 1;
            onStep(arr);
        }
        arr.highlight = {};
    }

    std::string name()       const override { return "Insertion Sort"; }
    std::string complexity() const override { return "O(n^2) avg/worst  |  O(n) best"; }
};