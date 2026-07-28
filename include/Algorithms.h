#pragma once
#include <map>
#include <string>
#include <vector>

struct AlgorithmInfo {
    std::string name, definition, working, bestCase, averageCase, worstCase, spaceComplexity;
    std::vector<std::string> advantages, disadvantages, applications;
};

class Algorithms {
public:
    Algorithms();
    void learnMenu() const;
    void visualizerMenu() const;
    const std::map<int, AlgorithmInfo>& catalog() const;
private:
    std::map<int, AlgorithmInfo> algorithms_;
    void showInfo(const AlgorithmInfo& info) const;
    void visualizeSort(const std::string& algorithm) const;
    void visualizeSearch(const std::string& algorithm) const;
    void visualizeGraph(const std::string& algorithm) const;
};
