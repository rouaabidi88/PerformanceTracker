#pragma once
#include <chrono>
#include <string>
#include <unordered_map>
#include <iostream>
#include <mutex>
#include "MemoryTracker.h"

class RegionProfiler
{
private:
    struct RegionData {
        std::chrono::high_resolution_clock::time_point startTime;
        size_t memoryStart;
        bool trackMemory;
    };

    std::unordered_map<std::string, RegionData> activeRegions;
    std::mutex mutex;

public:
    void StartRegion(const std::string& name, bool trackMemory = false);

    void EndRegion(const std::string& name);
};

