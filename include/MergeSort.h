#pragma once
#include <vector>
#include "ISortAlgorithm.h"

class MergeSort : public ISortAlgorithm {
public:
    void sort(SortArray& arr, StepCallback onStep) override {
        std::vector<int> aux(arr.size());
        mergeSort(arr, aux, 0, arr.size() - 1, onStep);
        arr.highlight = {};
    }

    std::string name()       const override { return "Merge Sort"; }
    std::string complexity() const override { return "O(n log n) always  |  O(n) space"; }

private:
    void mergeSort(SortArray& arr, std::vector<int>& aux,
                   std::size_t lo, std::size_t hi, StepCallback& onStep) {
        if (lo >= hi) return;
        std::size_t mid = lo + (hi - lo) / 2;
        mergeSort(arr, aux, lo,      mid, onStep);
        mergeSort(arr, aux, mid + 1, hi,  onStep);
        merge(arr, aux, lo, mid, hi, onStep);
    }

    void merge(SortArray& arr, std::vector<int>& aux,
               std::size_t lo, std::size_t mid, std::size_t hi,
               StepCallback& onStep) {
        for (std::size_t k = lo; k <= hi; ++k) aux[k] = arr.get(k);

        std::size_t i = lo, j = mid + 1;
        for (std::size_t k = lo; k <= hi; ++k) {
            arr.highlight = {};
            arr.highlight.comparing1 = static_cast<int>(i <= mid ? i : mid);
            arr.highlight.comparing2 = static_cast<int>(j <= hi  ? j : hi);
            onStep(arr);

            if (i > mid) {
                arr.set(k, aux[j++]);
            } else if (j > hi) {
                arr.set(k, aux[i++]);
            } else if (aux[j] < aux[i]) {
                arr.set(k, aux[j++]);
                arr.highlight.swapping1 = static_cast<int>(k);
                onStep(arr);
            } else {
                arr.set(k, aux[i++]);
                onStep(arr);
            }
        }
    }
};