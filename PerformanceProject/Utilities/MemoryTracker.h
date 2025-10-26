#pragma once
#include <unordered_map>
#include <mutex>
#include <iostream>

class MemoryTracker
{
private:
    static inline std::unordered_map<void*, size_t> allocations;
    static inline std::mutex mutex;

public:
    static void Add(void* ptr, size_t size) {
        std::lock_guard<std::mutex> lock(mutex);
        allocations[ptr] = size;
    }

    static void Remove(void* ptr) {
        std::lock_guard<std::mutex> lock(mutex);
        allocations.erase(ptr);
    }

    static size_t GetCurrentUsage() {
        std::lock_guard<std::mutex> lock(mutex);
        size_t total = 0;
        for (auto& [ptr, size] : allocations)
            total += size;
        return total;
    }
};

