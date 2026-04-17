#pragma once
#include "ISortAlgorithm.h"

class CocktailSort : public ISortAlgorithm {
public:
    void sort(SortArray& arr, StepCallback onStep) override {
        const std::size_t n = arr.size();
        bool swapped = true;
        std::size_t start = 0;
        std::size_t end = n - 1;

        while (swapped) {
            swapped = false;

            // Forward pass
            for (std::size_t i = start; i < end; ++i) {
                arr.highlight = {};
                arr.highlight.comparing1 = static_cast<int>(i);
                arr.highlight.comparing2 = static_cast<int>(i + 1);
                onStep(arr);

                if (arr.greater(i, i + 1)) {
                    arr.highlight.swapping1 = static_cast<int>(i);
                    arr.highlight.swapping2 = static_cast<int>(i + 1);
                    onStep(arr);
                    arr.swap(i, i + 1);
                    onStep(arr);
                    swapped = true;
                }
            }
            arr.highlight = {};
            arr.highlight.sorted = static_cast<int>(end);
            onStep(arr);
            if (end > 0) --end;

            if (!swapped) break;

            // Backward pass
            swapped = false;
            for (std::size_t i = end; i > start; --i) {
                arr.highlight = {};
                arr.highlight.comparing1 = static_cast<int>(i - 1);
                arr.highlight.comparing2 = static_cast<int>(i);
                onStep(arr);

                if (arr.greater(i - 1, i)) {
                    arr.highlight.swapping1 = static_cast<int>(i - 1);
                    arr.highlight.swapping2 = static_cast<int>(i);
                    onStep(arr);
                    arr.swap(i - 1, i);
                    onStep(arr);
                    swapped = true;
                }
            }
            arr.highlight = {};
            arr.highlight.sorted = static_cast<int>(start);
            onStep(arr);
            ++start;
        }
        arr.highlight = {};
    }

    std::string name()       const override { return "Cocktail Sort"; }
    std::string complexity() const override { return "O(n^2) avg/worst  |  O(n) best"; }
};