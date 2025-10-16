This repo implements the **Observer** design pattern in C++ with:
- Abstract interfaces: `Subject`, `Observer`
- Concrete `IntSubject` holding a single integer
- Two concrete observers: `LoggingObserver` and `StatsObserver`
- Unit tests using Catch2 (via CMake FetchContent)
- GitHub Actions CI that builds and runs tests on pushes to `main`

Requirements
- Ubuntu (lab machines)
- CMake >= 3.16
- A C++17 compiler (g++ or clang++)

Build & Run (no tests)
```bash
mkdir -p build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/observer_demo