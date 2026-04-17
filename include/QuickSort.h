#pragma once
#include "ISortAlgorithm.h"

class QuickSort : public ISortAlgorithm {
public:
    void sort(SortArray& arr, StepCallback onStep) override {
        quickSort(arr, 0, static_cast<int>(arr.size()) - 1, onStep);
        arr.highlight = {};
    }

    std::string name()       const override { return "Quick Sort"; }
    std::string complexity() const override { return "O(n log n) avg  |  O(n^2) worst"; }

private:
    void quickSort(SortArray& arr, int lo, int hi, StepCallback& onStep) {
        if (lo >= hi) return;
        int p = partition(arr, lo, hi, onStep);
        quickSort(arr, lo,     p - 1, onStep);
        quickSort(arr, p + 1,  hi,    onStep);
    }

    // Lomuto partition scheme — pivot is always the last element
    int partition(SortArray& arr, int lo, int hi, StepCallback& onStep) {
        int pivotVal = arr.get(static_cast<std::size_t>(hi));
        int i        = lo - 1;

        // Show pivot
        arr.highlight = {};
        arr.highlight.pivot = hi;
        onStep(arr);

        for (int j = lo; j < hi; ++j) {
            arr.highlight = {};
            arr.highlight.comparing1 = j;
            arr.highlight.comparing2 = hi; // pivot
            arr.highlight.pivot      = hi;
            onStep(arr);

            if (arr.get(static_cast<std::size_t>(j)) <= pivotVal) {
                ++i;
                if (i != j) {
                    arr.highlight.swapping1 = i;
                    arr.highlight.swapping2 = j;
                    onStep(arr);
                    arr.swap(static_cast<std::size_t>(i),
                             static_cast<std::size_t>(j));
                    onStep(arr);
                }
            }
        }

        // Place pivot in its final position
        int pivotPos = i + 1;
        arr.highlight = {};
        arr.highlight.swapping1 = pivotPos;
        arr.highlight.swapping2 = hi;
        onStep(arr);
        arr.swap(static_cast<std::size_t>(pivotPos),
                 static_cast<std::size_t>(hi));

        arr.highlight = {};
        arr.highlight.sorted = pivotPos;
        onStep(arr);

        return pivotPos;
    }
};