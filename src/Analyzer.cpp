#include "Analyzer.h"
#include "Utils.h"

#include <fstream>
#include <iostream>
#include <regex>
#include <stdexcept>

namespace {
const std::regex kFunctionPattern(
    R"(^\s*(?:[\w:<>~]+\s+)+([A-Za-z_]\w*)\s*\([^;]*\)\s*(?:const\s*)?\{)");
const std::regex kVariablePattern(
    R"(\b(?:int|long|double|float|char|bool|string|auto|std::string|vector\s*<[^>]+>)\s+[A-Za-z_]\w*)");
const std::regex kLoopPattern("\\b(for|while)\\s*\\(");

bool contains(const std::string& source, const std::string& expression) {
    return std::regex_search(source, std::regex(expression));
}

std::string reportFileName(const std::string& path) {
    std::string name = path;
    const std::size_t separator = name.find_last_of("\\/");
    if (separator != std::string::npos) {
        name = name.substr(separator + 1);
    }
    const std::size_t extension = name.find_last_of('.');
    if (extension != std::string::npos) {
        name = name.substr(0, extension);
    }
    return "data/reports/" + name + "_analysis.txt";
}
}  // namespace

std::string Analyzer::stripStringsAndComments(const std::string& line, bool& inBlockComment,
                                              std::size_t& commentCount) {
    std::string cleaned;
    bool inString = false;
    char delimiter = '\0';

    for (std::size_t index = 0; index < line.size(); ++index) {
        if (inBlockComment) {
            if (index + 1 < line.size() && line[index] == '*' && line[index + 1] == '/') {
                inBlockComment = false;
                ++index;
            }
            continue;
        }
        if (!inString && index + 1 < line.size() && line[index] == '/' && line[index + 1] == '/') {
            ++commentCount;
            break;
        }
        if (!inString && index + 1 < line.size() && line[index] == '/' && line[index + 1] == '*') {
            ++commentCount;
            inBlockComment = true;
            ++index;
            continue;
        }
        if ((line[index] == '\"' || line[index] == '\'') && (index == 0 || line[index - 1] != '\\')) {
            if (!inString) {
                inString = true;
                delimiter = line[index];
            } else if (delimiter == line[index]) {
                inString = false;
            }
            cleaned += ' ';
        } else {
            cleaned += inString ? ' ' : line[index];
        }
    }
    return cleaned;
}

std::string Analyzer::estimateComplexity(const AnalysisReport& report) {
    if (report.nestedLoops > 0) return "O(n^2)";
    if ((report.forLoops + report.whileLoops) > 0 && report.recursion > 0) return "O(n log n)";
    if ((report.forLoops + report.whileLoops) > 0) return "O(n)";
    if (report.recursion > 0) return "O(log n)";
    return "O(1)";
}

std::vector<std::string> Analyzer::suggestions(const AnalysisReport& report,
                                                 const std::vector<std::string>& source) {
    std::vector<std::string> result;
    if (report.nestedLoops > 0) result.push_back("Avoid nested loops when possible; consider hashing or a different algorithm.");
    if (report.variables > 12) result.push_back("Use focused scopes and meaningful variable names to improve readability.");
    if (report.forLoops > 0) result.push_back("Consider range-based loops where iteration does not require an index.");

    bool hasConst = false;
    for (const std::string& line : source) {
        if (line.find("const ") != std::string::npos) {
            hasConst = true;
            break;
        }
    }
    if (!hasConst) result.push_back("Use const for values and references that are not modified.");
    if (report.variables > 0) result.push_back("Review declared variables and remove any that are unused.");
    if (result.empty()) result.push_back("No major rule-based issues detected; keep functions focused and test edge cases.");
    return result;
}

AnalysisReport Analyzer::analyze(const std::string& filePath) const {
    std::ifstream input(filePath);
    if (!input) throw std::runtime_error("Unable to open the requested file.");

    AnalysisReport report;
    report.filePath = filePath;
    std::vector<std::string> source;
    std::string line;
    bool inBlockComment = false;
    int loopDepth = 0;

    while (std::getline(input, line)) {
        ++report.lines;
        source.push_back(line);
        if (Utils::trim(line).empty()) ++report.blankLines;

        const std::string code = stripStringsAndComments(line, inBlockComment, report.comments);
        if (contains(code, "^\\s*#\\s*include")) ++report.includes;
        if (contains(code, "\\bclass\\s+")) ++report.classes;
        if (contains(code, "\\bstruct\\s+")) ++report.structs;
        if (contains(code, "\\btemplate\\s*<")) ++report.templates;
        if (contains(code, "\\bnamespace\\s+")) ++report.namespaces;
        if (contains(code, "\\bif\\s*\\(")) ++report.ifStatements;
        if (contains(code, "\\belse\\b")) ++report.elseStatements;
        if (contains(code, "\\bswitch\\s*\\(")) ++report.switches;
        if (contains(code, "\\bfor\\s*\\(")) ++report.forLoops;
        if (contains(code, "\\bwhile\\s*\\(")) ++report.whileLoops;
        if (contains(code, "\\}\\s*while\\s*\\(")) ++report.doWhileLoops;
        if (std::regex_search(code, kFunctionPattern)) ++report.functions;

        if (std::regex_search(code, kLoopPattern)) {
            if (loopDepth > 0) ++report.nestedLoops;
            ++loopDepth;
        }
        for (char character : code) {
            if (character == '}' && loopDepth > 0) --loopDepth;
        }
        const std::sregex_iterator end;
        for (std::sregex_iterator match(code.begin(), code.end(), kVariablePattern); match != end; ++match) {
            ++report.variables;
        }
    }

    // Conservative recursion heuristic: repeated calls to common function names.
    for (const std::string name : {"main", "sort", "search", "solve"}) {
        int occurrences = 0;
        for (const std::string& sourceLine : source) {
            if (sourceLine.find(name + "(") != std::string::npos) ++occurrences;
        }
        if (occurrences > 1) ++report.recursion;
    }
    report.complexity = estimateComplexity(report);
    report.suggestions = suggestions(report, source);
    return report;
}

void Analyzer::printReport(const AnalysisReport& report) {
    Utils::title("Static Analysis Report");
    std::cout << "File: " << report.filePath << "\nEstimated complexity: " << report.complexity
              << "\n\nLines: " << report.lines << " (blank " << report.blankLines << ", comments " << report.comments << ")"
              << "\nFunctions: " << report.functions << "  Variables: " << report.variables
              << "\nLoops: for=" << report.forLoops << " while=" << report.whileLoops << " do-while=" << report.doWhileLoops
              << " nested=" << report.nestedLoops << "\nControl flow: if=" << report.ifStatements << " else=" << report.elseStatements
              << " switch=" << report.switches << "\nClasses=" << report.classes << " Structs=" << report.structs
              << " Templates=" << report.templates << " Namespaces=" << report.namespaces << " Includes=" << report.includes
              << " Recursion=" << report.recursion << "\n\nSuggestions:\n";
    for (const std::string& suggestion : report.suggestions) std::cout << "  - " << suggestion << "\n";
}

std::string Analyzer::saveReport(const AnalysisReport& report) {
    const std::string outputPath = reportFileName(report.filePath);
    std::ofstream output(outputPath);
    if (!output) throw std::runtime_error("Unable to create the analysis report.");
    output << "CodeInsight Static Analysis Report\nFile: " << report.filePath << "\nLines: " << report.lines
           << "\nBlank lines: " << report.blankLines << "\nComments: " << report.comments
           << "\nFunctions: " << report.functions << "\nVariables: " << report.variables
           << "\nFor loops: " << report.forLoops << "\nWhile loops: " << report.whileLoops
           << "\nNested loops: " << report.nestedLoops << "\nEstimated complexity: " << report.complexity << "\nSuggestions:\n";
    for (const std::string& suggestion : report.suggestions) output << "- " << suggestion << "\n";
    return outputPath;
}

void Analyzer::run() const {
    Utils::clearScreen();
    Utils::title("Static Code Analyzer");
    try {
        const AnalysisReport report = analyze(Utils::readLine("Path to a .cpp/.h file: "));
        if (report.lines == 0) std::cout << "The file is empty.\n";
        else {
            printReport(report);
            std::cout << "\nSaved report: " << saveReport(report) << "\n";
        }
    } catch (const std::exception& error) {
        Utils::color(Utils::Color::Red);
        std::cout << error.what() << "\n";
        Utils::color(Utils::Color::Default);
    }
    Utils::pause();
}
