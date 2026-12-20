# Laboratory Work 1 - LabManager

## Description

Development of a C++ utility for automatic project analysis and README generation.

## General information

- Project path: `D:\prjcts\LabManager`
- Generated: 2026-12-20 10:31:45
- Language: C++
- Standard: C++17

## Project statistics

| Metric | Value |
|---|---:|
| Source files | 4 |
| Header files | 4 |
| Total lines | 324 |
| Include directives (unique) | 14 |
| Main function | Found |

## Project files

- `src\functions.h`
- `src\main.cpp`
- `src\ProjectAnalyzer.cpp`
- `src\ProjectAnalyzer.h`
- `src\ReadmeGenerator.cpp`
- `src\ReadmeGenerator.h`
- `src\UserInput.cpp`
- `src\UserInput.h`

## Included libraries and headers

- `ProjectAnalyzer.h`
- `ReadmeGenerator.h`
- `algorithm`
- `chrono`
- `ctime`
- `filesystem`
- `fstream`
- `iomanip`
- `iostream`
- `limits`
- `regex`
- `set`
- `string`
- `vector`

## Build requirements

- GCC compiler
- CMake
- C++17 support

## Build instructions

```bash
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```
