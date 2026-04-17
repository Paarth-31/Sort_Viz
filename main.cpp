#include <memory>
#include "include/Visualizer.h"
#include "include/BubbleSort.h"
#include "include/SelectionSort.h"
#include "include/InsertionSort.h"
#include "include/MergeSort.h"
#include "include/QuickSort.h"
#include "include/HeapSort.h"
#include "include/ShellSort.h"
#include "include/CocktailSort.h"

//Composition Root: register algorithms, configure visualizer, run.
//Adding a new algorithm = add one line here + one new header file.

int main(){
    Visualizer::Config cfg;
    cfg.windowW = 1280;
    cfg.windowH = 720;
    cfg.arraySize = 80;
    cfg.delayMs = 8;
    Visualizer viz(cfg);

    // Register algorithms — shown in this order via Left/Right arrow keys
    viz.addAlgorithm(std::make_shared<BubbleSort>());
    viz.addAlgorithm(std::make_shared<SelectionSort>());
    viz.addAlgorithm(std::make_shared<InsertionSort>());
    viz.addAlgorithm(std::make_shared<MergeSort>());
    viz.addAlgorithm(std::make_shared<QuickSort>());
    viz.addAlgorithm(std::make_shared<HeapSort>());
    viz.addAlgorithm(std::make_shared<ShellSort>());
    viz.addAlgorithm(std::make_shared<CocktailSort>());

    viz.run();
    return 0;
}