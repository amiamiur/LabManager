#include "ProjectAnalyzer.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <regex>
#include <set>
#include <iostream>

namespace fs = std::filesystem;

ProjectInfo ProjectAnalyzer::analyze(const std::string& path) {
    ProjectInfo info;
    info.projectPath = path;

    std::set<std::string> uniqueIncludes;

    const std::regex includeRegex(
        R"(^\s*#\s*include\s*[<"]([^>"]+)[>"])"
    );

    const std::regex mainRegex(
        R"(\bmain\s*\()"
    );

    const std::vector<std::string> sourceExtensions = {
        ".cpp", ".c"
    };

    const std::vector<std::string> headerExtensions = {
        ".h", ".hpp"
    };

    try {
        for (fs::recursive_directory_iterator iterator(
         path,
         fs::directory_options::skip_permission_denied), end;
     iterator != end;
     ++iterator) {

            const auto& entry = *iterator;

            if (entry.is_directory()) {
                const std::string dirName =
                    entry.path().filename().string();

                if (dirName == ".git" ||
                    dirName == "build" ||
                    dirName == ".idea") {

                    iterator.disable_recursion_pending();
                    continue;
                    }
            }

            if (!entry.is_regular_file()) {
                continue;
            }

            const std::string extension =
                entry.path().extension().string();

            const bool isSource =
                std::find(sourceExtensions.begin(),
                          sourceExtensions.end(),
                          extension) != sourceExtensions.end();

            const bool isHeader =
                std::find(headerExtensions.begin(),
                          headerExtensions.end(),
                          extension) != headerExtensions.end();

            if (!isSource && !isHeader) {
                continue;
            }

            info.files.push_back(
                fs::relative(entry.path(), path).string()
            );

            if (isSource) {
                info.sourceFiles++;
            }

            if (isHeader) {
                info.headerFiles++;
            }

            std::ifstream file(entry.path());

            if (!file.is_open()) {
                continue;
            }

            std::string line;

            while (std::getline(file, line)) {
                info.totalLines++;

                std::smatch match;

                if (std::regex_search(line, match, includeRegex)) {
                    uniqueIncludes.insert(match[1].str());
                }

                if (std::regex_search(line, mainRegex)) {
                    info.hasMainFunction = true;
                }
            }
     }
    }
    catch (const fs::filesystem_error& error) {
        std::cerr << "Filesystem error: "
                  << error.what() << '\n';
    }

    info.includes.assign(
        uniqueIncludes.begin(),
        uniqueIncludes.end()
    );

    return info;
}