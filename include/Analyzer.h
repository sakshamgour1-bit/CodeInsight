#pragma once
#include <map>
#include <string>
#include <vector>

struct AnalysisReport {
    std::string filePath, complexity;
    std::size_t lines = 0, blankLines = 0, comments = 0, functions = 0, variables = 0;
    std::size_t forLoops = 0, whileLoops = 0, doWhileLoops = 0, ifStatements = 0, elseStatements = 0, switches = 0;
    std::size_t nestedLoops = 0, recursion = 0, classes = 0, structs = 0, templates = 0, namespaces = 0, includes = 0;
    std::vector<std::string> suggestions;
};

class Analyzer {
public:
    void run() const;
    AnalysisReport analyze(const std::string& filePath) const;
private:
    static std::string stripStringsAndComments(const std::string& line, bool& inBlockComment, std::size_t& commentCount);
    static std::string estimateComplexity(const AnalysisReport& report);
    static std::vector<std::string> suggestions(const AnalysisReport& report, const std::vector<std::string>& source);
    static std::string saveReport(const AnalysisReport& report);
    static void printReport(const AnalysisReport& report);
};
