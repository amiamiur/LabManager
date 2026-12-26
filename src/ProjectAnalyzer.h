#pragma once

#include <string>
#include <vector>

struct ProjectInfo {
    std::string projectPath;

    std::vector<std::string> files;
    std::vector<std::string> includes;

    int totalLines = 0;
    int sourceFiles = 0;
    int headerFiles = 0;

    bool hasMainFunction = false;
};

/// Анализирует C++-проект в указанной папке.
class ProjectAnalyzer {
public:
    /// Обходит папку рекурсивно и возвращает статистику по файлам.
    ProjectInfo analyze(const std::string& path);
};