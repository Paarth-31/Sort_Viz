#pragma once
#include <functional>
#include <string>
#include "SortArray.h"

// Callback type: called after every "step" (compare or swap).
// The visualizer registers a lambda here that pauses execution long enough to render one animation frame.
using StepCallback = std::function<void(SortArray&)>;

// All sorting algorithms implement this interface.
// OCP: add a new algorithm by adding a new class — nothing else changes.
class ISortAlgorithm {
public:
    virtual ~ISortAlgorithm() = default;

    // Sort arr in-place, calling onStep after every meaningful operation.
    // Implementations must call onStep after every compare/swap so the visualizer can animate each individual operation.
    virtual void sort(SortArray& arr, StepCallback onStep) = 0;

    // Short display name shown in the UI
    virtual std::string name() const = 0;

    // One-line description of the algorithm's complexity
    virtual std::string complexity() const = 0;
};