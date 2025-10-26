#pragma once
#include <chrono>
#include <string>
#include <iostream>
#include <iomanip>
#include "MemoryTracker.h"

class ScopedProfiler
{
private:
    std::string blockName;
    std::chrono::high_resolution_clock::time_point startTime;
    size_t memoryBefore;
    bool trackMemory;

public:
    ScopedProfiler(const std::string& name, bool trackMem = false);

    ~ScopedProfiler();
};

