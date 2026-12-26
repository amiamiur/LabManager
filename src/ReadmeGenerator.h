#pragma once

#include "ProjectAnalyzer.h"
#include <string>

/// Формирует Markdown-отчёт LAB_REPORT.md по результатам анализа.
class ReadmeGenerator {
public:
    /// Возвращает false, если пользователь отказался от перезаписи
    /// или файл не удалось записать.
    bool generate(
        const std::string& outputPath,
        const std::string& title,
        const std::string& description,
        const ProjectInfo& info
    );
};