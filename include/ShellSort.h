#pragma once
#include "ISortAlgorithm.h"

class ShellSort : public ISortAlgorithm {
public:
    void sort(SortArray& arr, StepCallback onStep) override {
        const std::size_t n = arr.size();
        for (std::size_t gap = n / 2; gap > 0; gap /= 2) {
            for (std::size_t i = gap; i < n; ++i) {
                int temp = arr.get(i);
                std::size_t j = i;

                arr.highlight = {};
                arr.highlight.pivot = static_cast<int>(i);
                onStep(arr);

                while (j >= gap && arr.lessVal(temp, j - gap)) {
                    arr.highlight = {};
                    arr.highlight.comparing1 = static_cast<int>(j - gap);
                    arr.highlight.comparing2 = static_cast<int>(j);
                    arr.highlight.pivot      = static_cast<int>(i);
                    onStep(arr);

                    arr.set(j, arr.get(j - gap));
                    arr.highlight.swapping1 = static_cast<int>(j - gap);
                    arr.highlight.swapping2 = static_cast<int>(j);
                    onStep(arr);

                    j -= gap;
                }
                arr.set(j, temp);
            }
        }
        arr.highlight = {};
    }

    std::string name()       const override { return "Shell Sort"; }
    std::string complexity() const override { return "O(n log^2 n) avg  |  O(n^2) worst"; }
};