#include "RegionProfiler.h"

void RegionProfiler::StartRegion(const std::string& name, bool trackMemory)
{
    std::lock_guard<std::mutex> lock(mutex);
    RegionData data;
    data.startTime = std::chrono::high_resolution_clock::now();
    data.trackMemory = trackMemory;
    data.memoryStart = trackMemory ? MemoryTracker::GetCurrentUsage() : 0;
    activeRegions[name] = data;
}

void RegionProfiler::EndRegion(const std::string& name)
{
    auto endTime = std::chrono::high_resolution_clock::now();

    std::lock_guard<std::mutex> lock(mutex);
    auto it = activeRegions.find(name);
    if (it != activeRegions.end()) {
        float elapsedMs = std::chrono::duration<float, std::milli>(endTime - it->second.startTime).count();

        std::cout << "[RegionProfiler] Region '" << name << "' took "
            << std::fixed << std::setprecision(3) << elapsedMs << " ms";

        if (it->second.trackMemory) {
            size_t memAfter = MemoryTracker::GetCurrentUsage();
            size_t memDelta = memAfter - it->second.memoryStart;
            std::cout << " | Memory change: " << memDelta / 1024.0 << " kb";
        }

        std::cout << std::endl;
        activeRegions.erase(it);
    }
    else {
        std::cout << "[RegionProfiler] Warning: Region '" << name << "' not started!" << std::endl;
    }
}
