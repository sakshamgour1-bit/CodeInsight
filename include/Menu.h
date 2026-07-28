#pragma once
#include "Algorithms.h"
#include "Analyzer.h"
#include "Performance.h"

class Menu {
public:
    void run();
private:
    Algorithms algorithms_;
    Analyzer analyzer_;
    Performance performance_;
    void dashboard() const;
    void about() const;
};
