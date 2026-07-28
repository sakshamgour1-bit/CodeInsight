#include <iostream>
#include <vector>

class Sample {
public:
    int sum(const std::vector<int>& values) const {
        int total = 0;
        for (int value : values) total += value;
        return total;
    }
};

int main() {
    Sample sample;
    std::cout << sample.sum({1, 2, 3}) << '\n';
}
