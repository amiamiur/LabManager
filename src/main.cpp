#include <filesystem>
#include <iostream>
#include <string>

#include "ProjectAnalyzer.h"
#include "ReadmeGenerator.h"

int main() {
    std::cout << "=============================\n";
    std::cout << "       LabManager v1.1\n";
    std::cout << "=============================\n\n";

    std::string projectPath;
    std::string title;
    std::string description;

    std::cout << "Enter project folder path: ";
    std::getline(std::cin, projectPath);

    if (projectPath.empty()) {
        std::cout << "Error: project path cannot be empty.\n";
        return 1;
    }

    if (!std::filesystem::is_directory(projectPath)) {
        std::cout << "Error: project folder does not exist.\n";
        return 1;
    }

    std::cout << "Enter lab work title: ";
    std::getline(std::cin, title);

    std::cout << "Enter task description: ";
    std::getline(std::cin, description);

    if (title.empty() || description.empty()) {
        std::cout << "Error: title and description cannot be empty.\n";
        return 1;
    }

    ProjectAnalyzer analyzer;
    ProjectInfo info = analyzer.analyze(projectPath);

    std::cout << "\n========== ANALYSIS ==========\n";
    std::cout << "Source files: " << info.sourceFiles << '\n';
    std::cout << "Header files: " << info.headerFiles << '\n';
    std::cout << "Total lines: " << info.totalLines << '\n';

    std::cout << "\nGenerating report...\n";

    ReadmeGenerator generator;

    if (!generator.generate(
            projectPath,
            title,
            description,
            info)) {
        return 1;
            }

    return 0;
}