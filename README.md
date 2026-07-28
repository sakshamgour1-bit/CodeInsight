# CodeInsight

**Learn | Analyze | Improve** — a C++17 console application for algorithm education, interactive visualization, introductory static analysis, and performance comparison.

## Features

- Reference material for ten sorting, searching, and graph algorithms.
- Step-by-step console visualizers with comparisons, swaps, passes, search bounds, and traversal output.
- Rule-based C++ static analysis: structure counts, comments, loops, nesting, selected language features, estimated complexity, and actionable suggestions.
- Automatic text reports in `data/reports/`.
- Sort-performance laboratory using identical random input and `std::chrono` timings.
- Robust input and file-path error handling; no third-party dependencies.

## Folder structure

```
CodeInsight/
├── include/       Public class interfaces
├── src/           Implementations and entry point
├── data/reports/  Generated analysis reports
├── samples/       A source file for trying the analyzer
├── CMakeLists.txt
└── README.md
```

## Architecture

The application keeps each responsibility in a focused class:

- `Menu` owns the application flow and delegates each dashboard option.
- `Algorithms` owns the educational catalog and interactive sort, search, and graph visualizers.
- `Analyzer` reads C++ source, derives a transparent rule-based report, and persists it.
- `Performance` benchmarks identical input across the five sorting implementations.
- `Utils` centralizes validated input, console presentation, random-data creation, and common formatting.

All source uses the C++ standard library only; no external packages are required.

## Build and run

With CMake:

```bash
cmake -S . -B build
cmake --build build
./build/CodeInsight
```

With g++:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/*.cpp -o CodeInsight
./CodeInsight
```

For a strict local quality gate, add `-Werror`:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude src/*.cpp -o CodeInsight
```

On Windows, run `build\\Debug\\CodeInsight.exe` or the executable produced by your selected generator. The included `CMakeLists.txt` works with the VS Code CMake Tools extension.

## Technologies

C++17, STL containers and algorithms, `chrono`, `filesystem`, `fstream`, `regex`, and `iomanip`.

## Screenshots

Add terminal screenshots here after running the Dashboard, Visualizer, Analyzer, and Performance Lab.

## Using the analyzer

Choose **Static Code Analyzer** and provide a relative or absolute path to a C++ source or header file. Try `samples/example.cpp` first. Reports are written automatically to `data/reports/<file>_analysis.txt`.

The complexity estimate is intentionally heuristic: it uses detected loops, nesting, and common recursive-call patterns. It is an educational signal, not a substitute for compiler or AST-based analysis.

## Future scope

Potential extensions include syntax-tree analysis, CSV/HTML reports, selectable visualization speed, and graph-file import.

## License

MIT License. You may use, modify, and distribute this project with attribution.
