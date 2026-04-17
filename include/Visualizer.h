#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <algorithm>
#include <chrono>
#include <memory>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
#include "SortArray.h"
#include "ISortAlgorithm.h"
#include "ArrayFactory.h"

// Color palette — DUAL TONE: pure black + vibrant orange
namespace Palette {
    const sf::Color Background  {  0,   0,   0, 255};   // pure black
    const sf::Color BarDefault  {255, 140,   0, 255};   // 🔥 vibrant orange (main bars)
    const sf::Color Comparing   {255, 220,  60, 255};   // bright amber/yellow (comparing)
    const sf::Color Swapping    {255,  70,  70, 255};   // bright red (swapping)
    const sf::Color Pivot       {200,  80, 255, 255};   // vivid purple (pivot)
    const sf::Color Sorted      { 80, 255, 140, 255};   // neon green (final position)

    const sf::Color TextPrimary {255, 255, 255, 255};   // white
    const sf::Color TextDim     {180, 180, 200, 255};   // light gray
    const sf::Color PanelBg     { 10,  10,  15, 240};   // almost-black semi-transparent panel
}

class Visualizer {
public:
    // --- Configuration ---
    // Explicit default constructor prevents "brace-enclosed initializer list"
    // errors on GCC/Clang when Config{} is used as a default parameter value.
    // --- Configuration ---
    struct Config {
        unsigned int windowW;
        unsigned int windowH;
        int          arraySize;
        int          delayMs;

        // Initialize in constructor instead of default member initializers
        Config()
            : windowW(1280)
            , windowH(720)
            , arraySize(80)
            , delayMs(8)
        {}
    };

    Visualizer(Config cfg = Config{})
        : m_cfg(cfg)
        , m_window(sf::VideoMode(cfg.windowW, cfg.windowH),
                "Sorting Algorithm Visualizer",
                sf::Style::Titlebar | sf::Style::Close)
        , m_sortRunning(false)
        , m_paused(false)
        , m_currentAlgo(0)
        , m_currentPattern(0)
    {
        m_window.setFramerateLimit(120);
        // Font fallbacks — tries common locations on Linux, macOS, Windows.
        // If none found, bars still render correctly; only text labels disappear.
        if (!m_font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf")    &&
            !m_font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")         &&
            !m_font.loadFromFile("/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf")           &&
            !m_font.loadFromFile("/usr/share/fonts/truetype/liberation/LiberationMono-Regular.ttf") &&
            !m_font.loadFromFile("/usr/share/fonts/TTF/DejaVuSansMono.ttf")                &&
            !m_font.loadFromFile("/System/Library/Fonts/Helvetica.ttc")                     &&
            !m_font.loadFromFile("C:/Windows/Fonts/consola.ttf")                            &&
            !m_font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            // No font found — install fonts-dejavu-core on Ubuntu:
            //   sudo apt install fonts-dejavu-core
        }
        resetArray();
    }

    // Register a sorting algorithm (call before run())
    void addAlgorithm(std::shared_ptr<ISortAlgorithm> algo) {
        m_algorithms.push_back(std::move(algo));
    }

    // Main loop — blocks until window is closed
    void run() {
        while (m_window.isOpen()) {
            handleEvents();

            if (m_sortRunning && !m_paused) {
                // Sorting happens via the step callback — nothing to poll here
            }

            render();
        }
    }

    // Called by the sort thread's step callback — renders one frame
    // and sleeps for the configured delay.
    void onStep(SortArray& arr) {
        // Process events on the main thread would deadlock — we just render
        render();
        std::this_thread::sleep_for(std::chrono::milliseconds(m_cfg.delayMs));

        // Honour pause: spin-wait until unpaused or stopped
        while (m_paused && m_sortRunning) {
            render();
            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }
    }

private:
    // ------------------------------------------------------------------
    // Array management
    // ------------------------------------------------------------------

    void resetArray() {
        static const char* patterns[] = {
            "Random", "Sorted", "Reverse Sorted", "Nearly Sorted", "All Same"
        };
        m_patternName = patterns[m_currentPattern % 5];

        std::vector<int> data;
        switch (m_currentPattern % 5) {
            case 0: data = ArrayFactory::random(m_cfg.arraySize);       break;
            case 1: data = ArrayFactory::sorted(m_cfg.arraySize);       break;
            case 2: data = ArrayFactory::reverseSorted(m_cfg.arraySize); break;
            case 3: data = ArrayFactory::nearlySorted(m_cfg.arraySize); break;
            case 4: data = ArrayFactory::allSame(m_cfg.arraySize);      break;
            default: data = ArrayFactory::random(m_cfg.arraySize);      break;
        }
        m_arr = std::make_unique<SortArray>(std::move(data));
        m_sortRunning = false;
        m_paused      = false;
        m_elapsed     = sf::Time::Zero;
        m_clock.restart();
    }

    // ------------------------------------------------------------------
    // Event handling
    // ------------------------------------------------------------------

    void handleEvents() {
        sf::Event event;
        while (m_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                m_sortRunning = false;
                m_window.close();
            }
            if (event.type == sf::Event::KeyPressed) {
                handleKey(event.key.code);
            }
        }
    }

    void handleKey(sf::Keyboard::Key key) {
        switch (key) {
            // Space — pause / resume
            case sf::Keyboard::Space:
                if (m_sortRunning) m_paused = !m_paused;
                break;

            // R — reset array
            case sf::Keyboard::R:
                resetArray();
                break;

            // Enter / S — start sort with current algorithm
            case sf::Keyboard::Return:
            case sf::Keyboard::S:
                if (!m_sortRunning && !m_algorithms.empty()) {
                    startSort();
                }
                break;

            // Left/Right — cycle algorithms
            case sf::Keyboard::Right:
                if (!m_sortRunning) {
                    m_currentAlgo = (m_currentAlgo + 1) % m_algorithms.size();
                    resetArray();
                }
                break;
            case sf::Keyboard::Left:
                if (!m_sortRunning) {
                    m_currentAlgo = (m_currentAlgo + m_algorithms.size() - 1)
                                    % m_algorithms.size();
                    resetArray();
                }
                break;

            // Up/Down — change array pattern
            case sf::Keyboard::Up:
                if (!m_sortRunning) {
                    ++m_currentPattern;
                    resetArray();
                }
                break;
            case sf::Keyboard::Down:
                if (!m_sortRunning) {
                    if (m_currentPattern > 0) --m_currentPattern;
                    resetArray();
                }
                break;

            // +/- — change array size
            case sf::Keyboard::Equal: // + key
                if (!m_sortRunning) {
                    m_cfg.arraySize = std::min(200, m_cfg.arraySize + 10);
                    resetArray();
                }
                break;
            case sf::Keyboard::Dash:  // - key
                if (!m_sortRunning) {
                    m_cfg.arraySize = std::max(10, m_cfg.arraySize - 10);
                    resetArray();
                }
                break;

            // [ ] — change animation speed
            case sf::Keyboard::LBracket:
                m_cfg.delayMs = std::min(200, m_cfg.delayMs + 5);
                break;
            case sf::Keyboard::RBracket:
                m_cfg.delayMs = std::max(0, m_cfg.delayMs - 5);
                break;

            default: break;
        }
    }

    // ------------------------------------------------------------------
    // Sorting (runs on the MAIN thread via step-callback yielding)
    // ------------------------------------------------------------------

    void startSort() {
        if (m_algorithms.empty()) return;
        m_sortRunning = true;
        m_paused      = false;
        m_arr->resetStats();
        m_clock.restart();

        auto& algo = m_algorithms[m_currentAlgo];

        // Run the sort synchronously — every call to onStep() renders a frame
        // and sleeps, giving the illusion of animation without threads.
        // We must keep polling events inside onStep's sleep loop.
        algo->sort(*m_arr, [this](SortArray& a) {
            handleEvents();
            if (!m_window.isOpen()) return;
            m_elapsed = m_clock.getElapsedTime();
            render();
            std::this_thread::sleep_for(std::chrono::milliseconds(m_cfg.delayMs));
            while (m_paused && m_sortRunning && m_window.isOpen()) {
                handleEvents();
                render();
                std::this_thread::sleep_for(std::chrono::milliseconds(16));
            }
        });

        m_elapsed     = m_clock.getElapsedTime();
        m_sortRunning = false;
        m_paused      = false;
    }

    // ------------------------------------------------------------------
    // Rendering
    // ------------------------------------------------------------------

    void render() {
        if (!m_window.isOpen()) return;
        m_window.clear(Palette::Background);

        renderBars();
        renderInfoPanel();
        // renderControls();

        m_window.display();
    }

    void renderBars() {
        if (!m_arr) return;

        const std::size_t n     = m_arr->size();
        const float       panelH = 115.f; // height reserved for info panel at top
        const float       w     = static_cast<float>(m_cfg.windowW);
        const float       h     = static_cast<float>(m_cfg.windowH) - panelH - 10.f;
        const float       barW  = w / static_cast<float>(n);
        const int         maxV  = m_cfg.arraySize; // max value == array size

        const auto& hl = m_arr->highlight;

        for (std::size_t i = 0; i < n; ++i) {
            int idx = static_cast<int>(i);

            // Choose bar color based on highlight state
            sf::Color color = Palette::BarDefault;
            if      (idx == hl.sorted)     color = Palette::Sorted;
            else if (idx == hl.pivot)      color = Palette::Pivot;
            else if (idx == hl.swapping1 ||
                     idx == hl.swapping2)  color = Palette::Swapping;
            else if (idx == hl.comparing1 ||
                     idx == hl.comparing2) color = Palette::Comparing;

            const float barH = (static_cast<float>(m_arr->get(i))
                                 / static_cast<float>(maxV)) * h;
            const float x    = static_cast<float>(i) * barW;
            const float y    = static_cast<float>(m_cfg.windowH) - barH - 5.f;

            sf::RectangleShape bar({barW - 2.f, barH}); // 1px gap between bars
            bar.setPosition(x, y);
            bar.setFillColor(color);
            m_window.draw(bar);
        }
    }

    // void renderInfoPanel() {
    //     // Semi-transparent panel at the top
    //     sf::RectangleShape panel({static_cast<float>(m_cfg.windowW), 95.f});
    //     panel.setFillColor(Palette::PanelBg);
    //     m_window.draw(panel);

    //     // subtle separator line
    //     sf::RectangleShape line({static_cast<float>(m_cfg.windowW), 1.f});
    //     line.setPosition(0.f, 95.f);
    //     line.setFillColor(sf::Color(255, 140, 0, 80));  // faint orange line
    //     m_window.draw(line);

    //     if (m_algorithms.empty() || !m_arr) return;

    //     const auto& algo = m_algorithms[m_currentAlgo];

    //     // Algorithm name — large
    //     drawText(algo->name(),       18, 18, 14,  Palette::TextPrimary, true);
    //     // Complexity
    //     drawText(algo->complexity(), 18, 40, 12,  Palette::TextDim);

    //     // Stats
    //     std::ostringstream stats;
    //     stats << "Comparisons: " << m_arr->comparisons()
    //           << "   Swaps: "    << m_arr->swaps()
    //           << "   Elements: " << m_cfg.arraySize
    //           << "   Speed: "    << (m_cfg.delayMs == 0 ? "MAX" : std::to_string(m_cfg.delayMs) + "ms");
    //     drawText(stats.str(), 18, 60, 11, Palette::TextDim);

    //     // Pattern + time
    //     std::ostringstream info;
    //     info << "Pattern: " << m_patternName;
    //     if (m_sortRunning) {
    //         info << "   Time: " << m_elapsed.asMilliseconds() << "ms";
    //     } else if (m_elapsed > sf::Time::Zero) {
    //         info << "   Done in: " << m_elapsed.asMilliseconds() << "ms";
    //     }
    //     drawText(info.str(), 18, 76, 11, Palette::TextDim);

    //     // Status badge top-right
    //     if (m_sortRunning && m_paused) {
    //         drawText("PAUSED", static_cast<float>(m_cfg.windowW) - 120, 18, 13, Palette::Comparing);
    //     } else if (m_sortRunning) {
    //         drawText("SORTING", static_cast<float>(m_cfg.windowW) - 120, 18, 13, Palette::Swapping);
    //     } else {
    //         drawText("READY", static_cast<float>(m_cfg.windowW) - 100, 18, 13, Palette::Sorted);
    //     }
    // }

    void renderInfoPanel() {
        // Semi-transparent panel at the top (slightly taller)
        sf::RectangleShape panel({static_cast<float>(m_cfg.windowW), 115.f});
        panel.setFillColor(Palette::PanelBg);
        m_window.draw(panel);

        if (m_algorithms.empty() || !m_arr) return;

        const auto& algo = m_algorithms[m_currentAlgo];

        // Algorithm name — large
        drawText(algo->name(),       18, 18, 14,  Palette::TextPrimary, true);
        // Complexity
        drawText(algo->complexity(), 18, 40, 12,  Palette::TextDim);

        // Stats
        std::ostringstream stats;
        stats << "Comparisons: " << m_arr->comparisons()
            << "   Swaps: "    << m_arr->swaps()
            << "   Elements: " << m_cfg.arraySize
            << "   Speed: "    << (m_cfg.delayMs == 0 ? "MAX" : std::to_string(m_cfg.delayMs) + "ms");
        drawText(stats.str(), 18, 60, 11, Palette::TextDim);

        // Pattern + time
        std::ostringstream info;
        info << "Pattern: " << m_patternName;
        if (m_sortRunning) {
            info << "   Time: " << m_elapsed.asMilliseconds() << "ms";
        } else if (m_elapsed > sf::Time::Zero) {
            info << "   Done in: " << m_elapsed.asMilliseconds() << "ms";
        }
        drawText(info.str(), 18, 76, 11, Palette::TextDim);

        // === NEW: Clean navigation hint (only when READY) ===
        if (!m_sortRunning) {
            std::string hint = "←→ Algorithm   ↑↓ Pattern   +/- Size   [/] Speed   S / Enter: Start";
            drawText(hint, 18, 92, 10, Palette::TextDim);
        }

        // Status badge top-right
        if (m_sortRunning && m_paused) {
            drawText("PAUSED", static_cast<float>(m_cfg.windowW) - 120, 18, 13, Palette::Comparing);
        } else if (m_sortRunning) {
            drawText("SORTING", static_cast<float>(m_cfg.windowW) - 120, 18, 13, Palette::Swapping);
        } else {
            drawText("READY", static_cast<float>(m_cfg.windowW) - 100, 18, 13, Palette::Sorted);
        }
    }

    void renderControls() {
        const float y = static_cast<float>(m_cfg.windowH) - 22.f;
        const std::string controls =
            "S: Sort   Space: Pause   R: Reset   "
            "\xe2\x86\x90\xe2\x86\x92: Algorithm   "   // ← →
            "\xe2\x86\x91\xe2\x86\x93: Pattern   "     // ↑ ↓
            "+/-: Size   [/]: Speed";
        drawText(controls, 10, y, 10, Palette::TextDim);
    }

    void drawText(const std::string& str, float x, float y,
                  unsigned int size, sf::Color color, bool bold = false) {
        sf::Text text;
        text.setFont(m_font);
        text.setString(str);
        text.setCharacterSize(size);
        text.setFillColor(color);
        text.setPosition(x, y);
        if (bold) text.setStyle(sf::Text::Bold);
        m_window.draw(text);
    }

    // ------------------------------------------------------------------
    // Members
    // ------------------------------------------------------------------

    Config                                   m_cfg;
    sf::RenderWindow                         m_window;
    sf::Font                                 m_font;
    std::unique_ptr<SortArray>               m_arr;
    std::vector<std::shared_ptr<ISortAlgorithm>> m_algorithms;

    bool        m_sortRunning;
    bool        m_paused;
    std::size_t m_currentAlgo;
    std::size_t m_currentPattern;
    std::string m_patternName;

    sf::Clock   m_clock;
    sf::Time    m_elapsed;
};