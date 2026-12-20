#pragma once

#include "ProjectAnalyzer.h"
#include <string>

class ReadmeGenerator {
public:
    bool generate(
        const std::string& outputPath,
        const std::string& title,
        const std::string& description,
        const ProjectInfo& info
    );
};