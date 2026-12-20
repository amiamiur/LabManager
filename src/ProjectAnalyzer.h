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

class ProjectAnalyzer {
public:
    ProjectInfo analyze(const std::string& path);
};