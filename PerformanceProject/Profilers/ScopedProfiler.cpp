#include "ScopedProfiler.h"

ScopedProfiler::ScopedProfiler(const std::string& name, bool trackMem) : blockName(name), trackMemory(trackMem)
{
    startTime = std::chrono::high_resolution_clock::now();
    if (trackMemory)
        memoryBefore = MemoryTracker::GetCurrentUsage();
}

ScopedProfiler::~ScopedProfiler()
{
    auto endTime = std::chrono::high_resolution_clock::now();
    float elapsedMs = std::chrono::duration<float, std::milli>(endTime - startTime).count();

    std::cout << "[ScopedProfiler] Block '" << blockName << "' took "
        << std::fixed << std::setprecision(3) << elapsedMs << " ms";

    if (trackMemory) {
        size_t memAfter = MemoryTracker::GetCurrentUsage();
        std::cout << " | Memory change: " << (memAfter - memoryBefore) / 1024.0 << " kb";
    }

    std::cout << std::endl;
}
