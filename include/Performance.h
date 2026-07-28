#pragma once
#include <cstddef>
#include <string>
#include <vector>

struct BenchmarkResult { std::string name; long long microseconds = 0; std::size_t comparisons = 0, swaps = 0; };
class Performance {
public:
    void run() const;
private:
    static BenchmarkResult benchmark(const std::string& name, std::vector<int> values);
    static void bubble(std::vector<int>& values, BenchmarkResult& result);
    static void selection(std::vector<int>& values, BenchmarkResult& result);
    static void insertion(std::vector<int>& values, BenchmarkResult& result);
    static void mergeSort(std::vector<int>& values, BenchmarkResult& result);
    static void quickSort(std::vector<int>& values, BenchmarkResult& result);
};
