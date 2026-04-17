# Sorting Algorithm Visualizer

A real-time, animated sorting algorithm visualizer built in **C++17** with **SFML 2.x**.  
Watch Bubble Sort, Merge Sort, Quick Sort and more come alive — bar by bar, swap by swap.

```
┌─────────────────────────────────────────────────────────┐
│ Quick Sort          O(n log n) avg | O(n²) worst        │
│ Comparisons: 312   Swaps: 89   Elements: 80   Speed: 8ms│
│ Pattern: Random    Time: 142ms              [ SORTING ] │
├─────────────────────────────────────────────────────────┤
│  ▐  ▐▐ ▐▐▐ ▐▐▐▐▐▐  ▐▐ ▐ ▐▐▐▐  ██  ▐▐▐▐  ▐▐▐▐▐ ██ ▐▐  │
│  (bars animated in amber/red/purple/green per state)    │
└─────────────────────────────────────────────────────────┘
```

---

## Features

- **6 algorithms** — Bubble, Selection, Insertion, Merge, Quick, Heap Sort
- **5 array patterns** — Random, Sorted, Reverse Sorted, Nearly Sorted, All Same
- **Live statistics** — comparison count, swap count, elapsed time
- **Colour-coded bars** — amber (comparing), red (swapping), purple (pivot), green (sorted)
- **Pause / Resume** mid-sort at any point
- **Adjustable speed** — from MAX (0ms delay) to step-by-step (200ms+)
- **Adjustable size** — 10 to 200 bars
- **OOP + SOLID design** — add a new algorithm in one file, nothing else changes

---

## Prerequisites

### 1. C++ Compiler (C++17 or later)

**Ubuntu / Debian / Linux Mint:**
```bash
sudo apt update
sudo apt install build-essential g++
```

**macOS:**
```bash
xcode-select --install
# or install via Homebrew:
brew install gcc
```

**Windows:**
- Install [MinGW-w64](https://www.mingw-w64.org/) or use [MSYS2](https://www.msys2.org/)
- Or install Visual Studio 2019+ with "Desktop development with C++"

---

### 2. SFML 2.x (Graphics Library)

> **Important:** This project uses **SFML 2.x** (not SFML 3). Make sure you install version 2.5 or 2.6.

**Ubuntu / Debian / Linux Mint:**
```bash
sudo apt update
sudo apt install libsfml-dev
```

**Fedora / RHEL / CentOS:**
```bash
sudo dnf install SFML-devel
```

**Arch Linux / Manjaro:**
```bash
sudo pacman -S sfml
```

**macOS (Homebrew):**
```bash
brew install sfml
```

**Windows (MSYS2):**
```bash
pacman -S mingw-w64-x86_64-sfml
```

**Windows (Manual):**
1. Download SFML 2.6 from https://www.sfml-dev.org/download.php
2. Extract to `C:\SFML`
3. See CMake instructions below for linking

---

### 3. Fonts (Linux only — for text labels)

The info panel text requires a TTF font. Install DejaVu fonts if you don't have them:

```bash
sudo apt install fonts-dejavu-core
```

> If no font is found, the bars still animate correctly — only the stats text at the top disappears.

---

### 4. CMake (optional — for CMake build)

```bash
sudo apt install cmake        # Linux
brew install cmake            # macOS
```

---

## Building

### Option A — Direct g++ (simplest)

```bash
g++ -std=c++17 -Wall -O2 -o sort_viz main.cpp \
    -lsfml-graphics -lsfml-window -lsfml-system
```

Run it:
```bash
./sort_viz
```

---

### Option B — CMake (recommended)

```bash
mkdir build
cd build
cmake ..
cmake --build .
./sort_viz
```

On **Windows with manual SFML install**, tell CMake where SFML lives:
```bash
cmake .. -DSFML_DIR="C:/SFML/lib/cmake/SFML"
```

---

### Option C — Windows (Visual Studio)

1. Open Visual Studio → Create New Project → CMake Project
2. Set `SFML_DIR` in `CMakeSettings.json` to your SFML cmake folder
3. Build and run

---

## Project Structure

```
sort_viz/
├── main.cpp                  ← Composition Root: registers algorithms
├── CMakeLists.txt
└── include/
    ├── ISortAlgorithm.h      ← Interface: all algorithms implement this
    ├── SortArray.h           ← Instrumented array (counts comparisons/swaps)
    ├── ArrayFactory.h        ← Generates 5 test patterns
    ├── Visualizer.h          ← SFML window, bar rendering, event loop
    ├── BubbleSort.h
    ├── SelectionSort.h
    ├── InsertionSort.h
    ├── MergeSort.h
    ├── QuickSort.h
    └── HeapSort.h
```

---

## Keyboard Controls

| Key | Action |
|-----|--------|
| `S` or `Enter` | Start sorting the current array |
| `Space` | Pause / Resume mid-sort |
| `R` | Reset — generate a fresh array |
| `←` / `→` | Cycle through algorithms |
| `↑` / `↓` | Cycle through array patterns |
| `+` | Increase array size (+10 bars) |
| `-` | Decrease array size (-10 bars) |
| `]` | Speed up animation (reduce delay) |
| `[` | Slow down animation (increase delay) |

---

## Bar Colour Guide

| Colour | Meaning |
|--------|---------|
| Steel blue | Default — untouched element |
| **Amber** | Currently being compared |
| **Red** | Currently being swapped |
| **Purple** | Pivot element (QuickSort) |
| **Green** | Placed in its final sorted position |

---

## Algorithms Included

| Algorithm | Time Complexity | Space | Notes |
|-----------|----------------|-------|-------|
| Bubble Sort | O(n²) avg, O(n) best | O(1) | Early exit if already sorted |
| Selection Sort | O(n²) always | O(1) | Minimal swaps |
| Insertion Sort | O(n²) avg, O(n) best | O(1) | Best on nearly-sorted data |
| Merge Sort | O(n log n) always | O(n) | Stable, needs aux buffer |
| Quick Sort | O(n log n) avg, O(n²) worst | O(log n) | Lomuto partition, pivot = last |
| Heap Sort | O(n log n) always | O(1) | In-place, not stable |

---

## How the Animation Works

No threads needed. The trick is the **step callback**:

```cpp
// Every algorithm calls onStep() after each compare/swap:
arr.highlight.comparing1 = i;
arr.highlight.comparing2 = j;
onStep(arr);   // → renders one frame, sleeps delayMs, handles pause
```

The sort itself is blocked during the sleep, giving frame-by-frame animation on a single thread. The `HighlightState` struct inside `SortArray` tells the renderer which bars to colour for each frame.

---

## Adding a New Algorithm

1. Create `include/ShellSort.h` implementing `ISortAlgorithm`:

```cpp
#pragma once
#include "ISortAlgorithm.h"

class ShellSort : public ISortAlgorithm {
public:
    void sort(SortArray& arr, StepCallback onStep) override {
        // your implementation — call onStep() after each compare/swap
    }
    std::string name()       const override { return "Shell Sort"; }
    std::string complexity() const override { return "O(n log² n) avg"; }
};
```

2. Add two lines to `main.cpp`:

```cpp
#include "include/ShellSort.h"
// ...
viz.addAlgorithm(std::make_shared<ShellSort>());
```

Nothing else changes. That's the Open/Closed Principle in action.

---

## Troubleshooting

**`error: could not convert '<brace-enclosed initializer list>' to 'Visualizer::Config'`**  
Make sure you have the latest `Visualizer.h` — this was fixed by adding `Config() = default;` to the struct.

**`error: libsfml-graphics.so: cannot open shared object file`**  
The SFML runtime libraries aren't on the path. Fix:
```bash
sudo ldconfig
# or set manually:
export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH
```

**`error: SFML/Graphics.hpp: No such file or directory`**  
SFML dev headers not installed. Run:
```bash
sudo apt install libsfml-dev
```

**Text/stats not showing in the window**  
No font found. Install DejaVu fonts:
```bash
sudo apt install fonts-dejavu-core
```

**Window opens and immediately closes**  
Usually a missing SFML runtime `.so`. Run from terminal to see the error message:
```bash
./sort_viz
```

**Slow animation even with `]` pressed**  
Press `]` multiple times — each press reduces delay by 5ms. Press until it reads `Speed: 0ms` for maximum speed.

---

## License

MIT — free to use, modify, and distribute.