#pragma once
#include "ISortAlgorithm.h"

class HeapSort : public ISortAlgorithm {
public:
    void sort(SortArray& arr, StepCallback onStep) override {
        const int n = static_cast<int>(arr.size());

        // Build max-heap (heapify from last non-leaf down to root)
        for (int i = n / 2 - 1; i >= 0; --i) {
            heapify(arr, n, i, onStep);
        }

        // Extract elements from heap one by one
        for (int i = n - 1; i > 0; --i) {
            arr.highlight = {};
            arr.highlight.swapping1 = 0;
            arr.highlight.swapping2 = i;
            onStep(arr);

            arr.swap(0, static_cast<std::size_t>(i));
            onStep(arr);

            arr.highlight = {};
            arr.highlight.sorted = i;
            onStep(arr);

            heapify(arr, i, 0, onStep);
        }
        arr.highlight = {};
    }

    std::string name()       const override { return "Heap Sort"; }
    std::string complexity() const override { return "O(n log n) always  |  O(1) space"; }

private:
    void heapify(SortArray& arr, int heapSize, int root, StepCallback& onStep) {
        int largest = root;
        int left    = 2 * root + 1;
        int right   = 2 * root + 2;

        arr.highlight = {};
        arr.highlight.pivot = root;

        if (left < heapSize) {
            arr.highlight.comparing1 = left;
            arr.highlight.comparing2 = largest;
            onStep(arr);
            if (arr.greater(static_cast<std::size_t>(left),
                            static_cast<std::size_t>(largest))) {
                largest = left;
            }
        }

        if (right < heapSize) {
            arr.highlight.comparing1 = right;
            arr.highlight.comparing2 = largest;
            onStep(arr);
            if (arr.greater(static_cast<std::size_t>(right),
                            static_cast<std::size_t>(largest))) {
                largest = right;
            }
        }

        if (largest != root) {
            arr.highlight = {};
            arr.highlight.swapping1 = root;
            arr.highlight.swapping2 = largest;
            onStep(arr);
            arr.swap(static_cast<std::size_t>(root),
                     static_cast<std::size_t>(largest));
            onStep(arr);
            heapify(arr, heapSize, largest, onStep);
        }
    }
};