#include "ReadmeGenerator.h"
#include <limits>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <algorithm>

namespace fs = std::filesystem;

bool ReadmeGenerator::generate(
    const std::string& outputPath,
    const std::string& title,
    const std::string& description,
    const ProjectInfo& info
) {
    fs::path reportPath =
        fs::path(outputPath) / "README.md";

    if (fs::exists(reportPath)) {
        std::cout << "README.md already exists. Overwrite? (y/n): ";

        char answer;
        std::cin >> answer;
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        if (answer != 'y' && answer != 'Y') {
            std::cout << "Generation cancelled.\n";
            return false;
        }
    }

    std::ofstream file(reportPath);

    if (!file.is_open()) {
        std::cerr << "Error: cannot create LAB_REPORT.md\n";
        return false;
    }

    const auto now = std::chrono::system_clock::now();
    const std::time_t currentTime =
        std::chrono::system_clock::to_time_t(now);

    file << "# " << title << "\n\n";

    file << "## Description\n\n";
    file << description << "\n\n";

    file << "## General information\n\n";
    file << "- Project path: `" << info.projectPath << "`\n";
    file << "- Generated: "
         << std::put_time(std::localtime(&currentTime),
                          "%Y-%m-%d %H:%M:%S")
         << "\n";
    file << "- Language: C++\n";
    file << "- Standard: C++17\n\n";

    file << "## Project statistics\n\n";
    file << "| Metric | Value |\n";
    file << "|---|---:|\n";
    file << "| Source files | " << info.sourceFiles << " |\n";
    file << "| Header files | " << info.headerFiles << " |\n";
    file << "| Total lines | " << info.totalLines << " |\n";
    file << "| Include directives (unique) | "
         << info.includes.size() << " |\n";
    file << "| Main function | "
         << (info.hasMainFunction ? "Found" : "Not found")
         << " |\n\n";

    file << "## Project files\n\n";

    for (const auto& name : info.files) {
        file << "- `" << name << "`\n";
    }

    file << "\n## Included libraries and headers\n\n";

    for (const auto& name : info.includes) {
        file << "- `" << name << "`\n";
    }

    file << "\n## Build requirements\n\n";
    file << "- GCC compiler\n";
    file << "- CMake\n";
    file << "- C++17 support\n\n";

    file << "## Build instructions\n\n";
    file << "```bash\n";
    file << "cmake -S . -B build -G \"MinGW Makefiles\"\n";
    file << "cmake --build build\n";
    file << "```\n";

    file.close();

    if (!file) {
        std::cerr << "Error while writing report.\n";
        return false;
    }

    std::cout << "README.md generated successfully!\n";

    return true;
}