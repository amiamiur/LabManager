#include "ProjectAnalyzer.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <set>

namespace fs = std::filesystem;

namespace {

bool isSourceFile(const fs::path& path) {
    const auto extension = path.extension();
    return extension == ".cpp" || extension == ".c";
}

bool isHeaderFile(const fs::path& path) {
    const auto extension = path.extension();
    return extension == ".h" || extension == ".hpp";
}

bool isIgnoredDirectory(const fs::path& path) {
    const auto name = path.filename();
    return name == ".git" || name == "build" || name == ".idea";
}

/// Убирает из строки комментарии и содержимое строковых литералов,
/// чтобы слово main внутри них не считалось функцией.
/// inBlockComment хранит состояние между строками файла.
std::string stripCommentsAndStrings(const std::string& line, bool& inBlockComment) {
    std::string code;
    char quote = '\0';

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char current = line[i];
        const char next = i + 1 < line.size() ? line[i + 1] : '\0';

        if (inBlockComment) {
            if (current == '*' && next == '/') {
                inBlockComment = false;
                ++i;
            }
        } else if (quote != '\0') {
            if (current == '\\') {
                ++i;
            } else if (current == quote) {
                quote = '\0';
            }
        } else if (current == '/' && next == '/') {
            break;
        } else if (current == '/' && next == '*') {
            inBlockComment = true;
            ++i;
        } else if (current == '"' || current == '\'') {
            quote = current;
        } else {
            code += current;
        }
    }

    return code;
}

/// Подсчитывает строки одного файла, собирает #include и ищет main().
void analyzeFile(const fs::path& path, ProjectInfo& info,
                 std::set<std::string>& includes) {
    // Регулярные выражения создаются один раз за всё время работы программы.
    static const std::regex includeRegex(R"(^\s*#\s*include\s*[<"]([^>"]+)[>"])");
    static const std::regex mainRegex(R"(\bmain\s*\()");

    std::ifstream file(path);
    if (!file.is_open()) {
        return;
    }

    std::string line;
    bool inBlockComment = false;

    while (std::getline(file, line)) {
        ++info.totalLines;

        const bool startedInComment = inBlockComment;
        const std::string code = stripCommentsAndStrings(line, inBlockComment);

        // Дешёвая проверка find() отсекает большинство строк до regex.
        std::smatch match;
        if (!startedInComment && line.find('#') != std::string::npos &&
            std::regex_search(line, match, includeRegex)) {
            includes.insert(match[1].str());
        }

        if (!info.hasMainFunction && code.find("main") != std::string::npos &&
            std::regex_search(code, mainRegex)) {
            info.hasMainFunction = true;
        }
    }
}

}  // namespace

ProjectInfo ProjectAnalyzer::analyze(const std::string& path) {
    ProjectInfo info;
    info.projectPath = path;

    std::set<std::string> includes;

    try {
        fs::recursive_directory_iterator iterator(
            path, fs::directory_options::skip_permission_denied);

        for (; iterator != fs::recursive_directory_iterator(); ++iterator) {
            const fs::directory_entry& entry = *iterator;

            if (entry.is_directory()) {
                if (isIgnoredDirectory(entry.path())) {
                    iterator.disable_recursion_pending();
                }
                continue;
            }

            const bool isSource = isSourceFile(entry.path());
            const bool isHeader = isHeaderFile(entry.path());

            if (!entry.is_regular_file() || (!isSource && !isHeader)) {
                continue;
            }

            info.files.push_back(fs::relative(entry.path(), path).string());
            info.sourceFiles += isSource;
            info.headerFiles += isHeader;

            analyzeFile(entry.path(), info, includes);
        }
    } catch (const fs::filesystem_error& error) {
        std::cerr << "Filesystem error: " << error.what() << '\n';
    }

    info.includes.assign(includes.begin(), includes.end());
    return info;
}
